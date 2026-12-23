/**
 * @file AppPlay.cpp
 * @brief The mission on screen: stepping the World, what of it is drawn when, the calls and warnings it brings, the
 *        pause, and what follows a mission (the instruments beside the field: AppHud.cpp).
 * @author Rene Weller
 */
#include "App.h"

#include "Crash.h"
#include "Files.h"
#include "Lang.h"
#include "Rumble.h"
#include "Survival.h"
#include "Ui.h"

#include <raylib.h>

#include <algorithm>
#include <ctime>
#include <filesystem>
#include <cmath>

namespace zenith
{

void App::startMission( const std::string &name )
{
    const LevelDef *lv = m_cat.level( name );
    if ( !lv ) return;
    m_level = name;
    crash::context( "mission " + name );
    // The set-up, written down first: the replay starts the same World from it.
    bool         camp = m_mode == ModeE::CAMPAIGN && !m_practice;
    ReplayHeader head;
    head.m_version = ZENITH_VERSION;
    head.m_mode = m_mode;
    head.m_mission = name;
    head.m_difficulty = camp ? m_camp.m_difficulty : m_diff;
    // The survival flight's World plays from its own seed too: a day's flight is the same for everyone.
    head.m_seed = m_survival ? m_survivalSeed : (uint32_t)( GetTime() * 1000.0 ) ^ 0x5eed;
    head.m_rules = m_survival ? m_rules : 0;
    head.m_data = m_cat.m_hash;
    head.m_lang = language();
    if ( camp )
    {
        // The campaign: New Game+ makes it harder; for two, the second pilot flies with gear of their own.
        head.m_ngPlus = m_camp.m_plus;
        head.m_pilots = m_camp.m_coop ? 2 : 1;
        head.m_load[0] = m_camp.m_load;
        head.m_load[1] = m_camp.m_load2;
    }
    else if ( m_practice )
    {
        head.m_pilots = 1;
        head.m_load[0] = practiceLoad( *lv );
    }
    else
    {
        head.m_pilots = m_players;
        for ( int i = 0; i < m_players; ++i )
        {
            head.m_load[i] = m_carry[i];
            head.m_lives[i] = std::max( 0, m_lives[i] - 1 );
            head.m_score[i] = m_score[i];
        }
    }
    if ( m_mode == ModeE::EXPEDITION )
    {
        // A stretch: the run says the seed, the gear, the refits and the armour left.
        ReplayHeader h = expeditionHeader( m_expMap, m_exp );
        h.m_version = head.m_version;
        h.m_data = head.m_data;
        h.m_lang = head.m_lang;
        head = h;
    }
    m_players = head.m_pilots;
    startWorld( m_world, m_cat, head );
    if ( !m_school && m_mode != ModeE::EXPEDITION ) m_prof.m_flown.insert( name );
    m_rec.begin( head );
    loadGhost();
    {
        char   stamp[32];
        time_t now = time( nullptr );
        strftime( stamp, sizeof( stamp ), "%Y%m%d-%H%M%S", localtime( &now ) );
        m_recPath = userDir() + "replays/" + stamp + "_" + name + ReplayExt;
        // Two missions begun in the same second (a quick restart) keep two files.
        for ( int n = 2; std::filesystem::exists( m_recPath ); ++n )
            m_recPath = userDir() + "replays/" + stamp + "_" + name + "_" + std::to_string( n ) + ReplayExt;
    }
    m_replaying = false;
    m_bossHit = false;
    m_view.setTheme( m_cat, m_opt.m_theme.empty() ? lv->m_theme : m_opt.m_theme, lv->m_seed );
    m_view.reset();
    m_motion.reset();
    m_audio.music( lv->m_music );
    m_acc = 0;
    m_paused = false;
    m_radio.clear();
    m_radioT = 0;
    m_warnT = 0;
    m_hasBossSave = false;
    m_bossTries = 0;
    m_themeT = 0;
    m_themeNext.clear();
    m_introT = 0;
    m_outroT = -1;
    go( ScreenE::PLAY );
}

bool App::endsEpisode() const
{
    const LevelDef *lv = m_world.m_level;
    if ( !lv || lv->m_isSecret ) return false;
    for ( const std::string &n : lv->m_next )
        if ( const LevelDef *to = m_cat.level( n ) )
            if ( to->m_episode == lv->m_episode ) return false;
    return true;
}

std::string App::bossMusic( int episode, bool last ) const
{
    if ( episode < 1 || episode > 6 ) return "boss";
    // The campaign's last boss and the epilogue's have pieces of their own.
    auto it = m_cat.m_episodes.find( episode );
    if ( last && it != m_cat.m_episodes.end() )
    {
        auto next = m_cat.m_episodes.find( episode + 1 );
        if ( next == m_cat.m_episodes.end() && it->second.m_epilogue ) return "e" + std::to_string( episode ) + "_final";
        if ( next == m_cat.m_episodes.end() || ( next->second.m_epilogue && !it->second.m_epilogue ) ) return "final";
    }
    // The boss at an episode's end has the episode's own piece; those on the way share another.
    const std::string own = "e" + std::to_string( episode ) + "_boss";
    return !last && m_audio.has( own + "2" ) ? own + "2" : own;
}

void App::startBossRush()
{
    // A mission made of every boss, one after the other, in space.
    m_cat.m_levels["bossrush"] = bossRush( m_cat );
    // The pilot's own guns at full power, with the strongest generator and shield to carry them.
    m_carry[0] = m_cat.m_arcadeShips[(size_t)m_pilot[0]].m_loadout;
    m_carry[0].m_frontLv = 11;
    if ( m_carry[0].m_rear.empty() ) m_carry[0].m_rear = part::BestRear;
    m_carry[0].m_rearLv = 9;
    if ( m_cat.generator( part::BestGen ) ) m_carry[0].m_gen = part::BestGen;
    if ( m_cat.shield( part::BestShield ) ) m_carry[0].m_shield = part::BestShield;
    m_lives[0] = 3;
    m_score[0] = 0;
    // For two: the second pilot's own hull and guns, made the same way.
    if ( m_players > 1 )
    {
        m_carry[1] = m_cat.m_arcadeShips[(size_t)m_pilot[1]].m_loadout;
        m_carry[1].m_frontLv = 11;
        if ( m_carry[1].m_rear.empty() ) m_carry[1].m_rear = part::BestRear;
        m_carry[1].m_rearLv = 9;
        m_carry[1].m_gen = m_carry[0].m_gen;
        m_carry[1].m_shield = m_carry[0].m_shield;
        m_lives[1] = 3;
        m_score[1] = 0;
    }
    m_episode = 5;
    m_run = { "bossrush" };
    m_runIdx = 0;
    startMission( "bossrush" );
}

void App::endMission( bool won )
{
    m_last = m_world.m_stats;
    if ( m_school )
    {
        // The flight school keeps only that it was finished (schoolStep wrote it down).
        m_school = m_practice = false;
        m_prof.save( userDir() + "profile.txt" );
        newDemo();
        go( ScreenE::MAIN );
        return;
    }
    m_prof.m_kills += m_last.m_kills;
    logMission( won ? "won" : "lost" );
    saveReplay( won );
    countMission( won );
    if ( m_practice )
    {
        // A practice flight keeps nothing but the log.
        go( won ? ScreenE::RESULTS : ScreenE::FAILED );
        return;
    }
    if ( m_mode == ModeE::EXPEDITION )
    {
        endStretch( won );
        return;
    }
    for ( const std::string &c : m_last.m_cubes ) m_prof.m_cubes.insert( c );
    // The mission's medal (campaign and arcade); the best one is kept.
    m_medal = 0;
    m_medalNew = false;
    if ( won && m_world.m_level && !m_survival && m_mode != ModeE::BOSSRUSH )
    {
        m_medal = medalOf( won );
        int &best = m_prof.m_medals[m_world.m_level->m_name];
        m_medalNew = m_medal > best;
        best = std::max( best, m_medal );
        int golds = 0;
        for ( const auto &[n, md] : m_prof.m_medals ) golds += md >= 3 ? 1 : 0;
        m_feats.max( "gold", golds );
        checkFeats();
    }
    // An arcade mission flown alone: its best flight becomes the ghost of the next one.
    if ( won && m_mode == ModeE::ARCADE && !m_survival && m_players == 1 )
    {
        long long gain = m_world.m_players[0].m_score - m_ghostBase;
        if ( gain > m_ghostBest || m_ghost.empty() ) saveGhost( gain );
    }
    if ( m_mode == ModeE::CAMPAIGN )
    {
        if ( !won )
        {
            go( ScreenE::FAILED );
            return;
        }
        const Player &p = m_world.m_players[0];
        m_earned = p.m_credits;
        m_camp.m_credits += p.m_credits;
        m_camp.m_score += p.m_score;
        m_earned2 = 0;
        if ( m_camp.m_coop )
        {
            const Player &p2 = m_world.m_players[1];
            m_earned2 = p2.m_credits;
            m_camp.m_credits2 += p2.m_credits;
            m_camp.m_score2 += p2.m_score;
        }
        m_camp.m_done.insert( m_level );
        m_camp.m_last = m_level;
        ++m_camp.m_missions;
        m_camp.m_kills += m_last.m_kills;
        m_camp.m_seconds += m_last.m_time;
        m_newCubes.clear();
        for ( const std::string &c : m_last.m_cubes )
            if ( m_camp.m_cubes.insert( c ).second ) m_newCubes.push_back( c );
        for ( const std::string &pl : m_last.m_plans ) m_camp.m_plans.insert( pl );
        m_secretFound = false;
        const LevelDef *lv = m_cat.level( m_level );
        for ( const std::string &key : m_last.m_keys )
        {
            m_camp.m_keys.insert( key );
            if ( lv && key == lv->m_secretKey ) m_secretFound = true;
        }
        saveCampaign();
        go( ScreenE::RESULTS );
        return;
    }
    // Arcade and boss rush.
    for ( int i = 0; i < m_players; ++i )
    {
        const Player &p = m_world.m_players[i];
        m_score[i] = p.m_score;
        m_carry[i] = p.m_load;
        m_lives[i] = p.m_lives + ( p.m_alive ? 1 : 0 );
        if ( m_last.m_spawned > 0 && m_last.m_kills >= m_last.m_spawned ) m_score[i] += 10000;
    }
    if ( m_mode == ModeE::BOSSRUSH && !won && m_hasBossSave )
    {
        go( ScreenE::FAILED );
        return;
    }
    if ( m_survival )
    {
        // The survival flight: its time counts; a day's or a week's flight keeps its best score, and its best
        // flight becomes the ghost the next flights of the same seed fly against.
        if ( m_daily || m_weekly || !m_challenge.empty() )
        {
            long long &best = !m_challenge.empty() ? m_prof.m_challenges[m_challenge] : m_weekly ? m_prof.m_weekly[thisWeek()] : m_prof.m_daily[today()];
            if ( m_score[0] > m_ghostBest || m_ghost.empty() ) saveGhost( m_score[0] );
            best = std::max( best, m_score[0] );
        }
        m_scoreKey = diffKey();
        m_name = "PILOT";
        m_nameCursor = 0;
        m_prof.save( userDir() + "profile.txt" );
        go( m_prof.place( m_scoreKey, m_score[0] ) >= 0 ? ScreenE::NAME : ScreenE::SCORES );
        return;
    }
    if ( m_mode == ModeE::BOSSRUSH )
    {
        m_scoreKey = diffKey();
        m_name = "PILOT";
        m_nameCursor = 0;
        go( m_prof.place( m_scoreKey, m_score[0] + ( m_players > 1 ? m_score[1] : 0 ) ) >= 0 ? ScreenE::NAME : ScreenE::SCORES );
        return;
    }
    go( ScreenE::RESULTS );
}

void App::play( float dt )
{
    if ( m_photo )
    {
        photoMode( dt );
        return;
    }
    // The pause.
    if ( m_outroT < 0 && m_in.pause() && m_t > 0.2f )
    {
        m_paused = !m_paused;
        m_pauseSel = 0;
        m_audio.play( m_paused ? SfxE::BACK : SfxE::OK );
    }
    if ( !m_paused && !IsWindowFocused() && !m_in.scripted() && m_opt.m_video.empty() && m_outroT < 0 && m_screen == ScreenE::PLAY )
        m_paused = true;
    // How far the picture moves on: the time the steps and the way to the next one take, so that what the renderer
    // moves by itself (sparks, smoke, burned places on the ground) keeps the field's pace, slowed or hurried too.
    float moved = m_paused ? 0.0f : dt;
    if ( !m_paused )
    {
        const float start = m_acc;
        // The aid "game speed" slows the whole game down.
        m_acc += dt * clampf( m_set.m_speed, 0.5f, 1.0f );
        int steps = 0;
        // The mouse on the field (the renderer's pixels are the screen's).
        Vector2 mp = GetMousePosition();
        float   s = m_view.pixelScale();
        Vector2 mf = { FieldW * 0.5f + ( mp.x - GetScreenWidth() * 0.5f ) / s, FieldH * 0.5f + ( mp.y - GetScreenHeight() * 0.5f ) / s };
        if ( m_in.scripted() ) m_acc = Dt * 120;   // the app test: two seconds of mission a frame
        if ( m_replaying ) m_acc += dt * ( m_replaySpeed - clampf( m_set.m_speed, 0.5f, 1.0f ) );
        while ( m_acc >= Dt && steps < ( m_in.scripted() ? 120 : 5 * m_replaySpeed ) )
        {
            PlayerInput in[2];
            if ( m_replaying )
            {
                // A replay: its marks first (a boss fought again, a continue), then the step's recorded inputs.
                for ( ReplayMarkE mk : m_play.marks() )
                {
                    if ( mk == ReplayMarkE::RETRY ) retryBoss();
                    else continueArcade( m_world );
                }
                if ( !m_play.next( in ) )
                {
                    m_replayEnd = true;
                    m_acc = 0;
                    break;
                }
            }
            for ( int i = 0; i < 2 && !m_replaying; ++i )
            {
                if ( !m_world.m_players[i].m_active ) continue;
                in[i] = m_opt.m_auto || m_in.scripted() ? autopilot( m_world, i ) : m_in.player( i, m_players, m_set.m_mouse ? &mf : nullptr, m_set.m_autofire );
                // The aid "auto-bomb": the special fires by itself when the armour is nearly gone and a bullet is close.
                const Player &p = m_world.m_players[i];
                m_autoBombT[i] = std::max( 0.0f, m_autoBombT[i] - Dt );
                if ( m_set.m_autoBomb && p.m_alive && p.m_special && p.m_charges > 0 && m_autoBombT[i] <= 0 &&
                     p.m_armor < p.m_armorMax * 0.25f )
                    for ( const Bullet &b : m_world.m_bullets )
                        if ( !b.m_player && !b.m_dead && dist2( b.m_pos, p.m_pos ) < 110.0f * 110.0f )
                        {
                            in[i].m_special = true;
                            m_autoBombT[i] = 2.0f;
                            break;
                        }
            }
            if ( !m_replaying )
            {
                // What the World gets is what the replay keeps, to the bit.
                for ( int i = 0; i < 2; ++i ) in[i] = quantize( in[i] );
                m_rec.push( in );
            }
            m_motion.keep( m_world );
            m_world.step( in );
            if ( m_school ) schoolStep( in[0] );
            ghostStep();
            m_in.consumed();
            m_view.events( m_world );
            m_audio.events( m_world );
            // The checkpoint: the campaign and the boss rush may fight a lost boss again from here.
            for ( const SimEvent &e : m_world.m_events )
            {
                if ( e.m_type == EvE::BOSSSTART )
                {
                    if ( !m_replaying && m_mode != ModeE::EXPEDITION ) m_prof.m_bosses.insert( m_level );
                    m_bossHit = false;
                    if ( m_mode == ModeE::CAMPAIGN || m_mode == ModeE::BOSSRUSH )
                    {
                        m_bossSave = m_world;
                        m_hasBossSave = true;
                        m_bossTries = 0;
                    }
                }
                else if ( e.m_type == EvE::PLAYERHIT && m_world.boss() >= 0 )
                    m_bossHit = true;
                else if ( e.m_type == EvE::BOSSDIE && !m_replaying && !m_practice )
                {
                    // A boss down without a scratch, or after a fight lost before.
                    if ( !m_bossHit ) m_feats.add( "boss_nohit" );
                    if ( m_bossTries > 0 ) m_feats.add( "bossretries" );
                    checkFeats();
                }
            }
            for ( const SimEvent &e : m_world.m_events )
            {
                if ( e.m_type == EvE::TEXT )
                {
                    const StoryDef *st = m_cat.story( e.m_name );
                    if ( st )
                    {
                        std::string all;
                        for ( const std::string &l : st->m_text ) all += ( all.empty() ? "" : " " ) + l;
                        m_radio = all;
                        m_radioFrom = st->m_from;
                        m_radioT = 0;
                        m_audio.play( SfxE::BLIP );
                        m_audio.voice( e.m_name, language() );
                    }
                }
                else if ( e.m_type == EvE::THEME )
                {
                    // A flash of light hides the change of ground (the jump into orbit, out of the clouds).
                    m_themeNext = e.m_name;
                    m_themeT = 1.0f;
                }
                else if ( e.m_type == EvE::WARN )
                {
                    m_warnT = 3.0f;
                    // The boss's music, unless the mission chose its own.
                    bool own = false;
                    if ( m_world.m_level )
                        for ( const LevelEvent &ev : m_world.m_level->m_events )
                            if ( ev.m_type == "music" ) own = true;
                    if ( !own )
                    {
                        int ep = m_world.m_level ? m_world.m_level->m_episode : 0;
                        bool last = m_mode == ModeE::CAMPAIGN && endsEpisode();
                        m_audio.music( bossMusic( ep, last ) );
                    }
                }
                // The pad shakes with what the pilot feels: hits, big blasts nearby, a boss going down.
                auto shake = [&]( float low, float high, float t ) {
                    if ( !m_set.m_rumble ) return;
                    m_rumbleLow = std::max( m_rumbleLow, low );
                    m_rumbleHigh = std::max( m_rumbleHigh, high );
                    m_rumbleT = std::max( m_rumbleT, t );
                };
                if ( e.m_type == EvE::PLAYERHIT ) shake( e.m_b > 0.5f ? 0.1f : 0.45f, e.m_b > 0.5f ? 0.35f : 0.7f, 0.14f );
                else if ( e.m_type == EvE::PLAYERDIE ) shake( 1.0f, 0.8f, 0.6f );
                else if ( e.m_type == EvE::BOSSDIE ) shake( 0.9f, 0.5f, 0.9f );
                else if ( e.m_type == EvE::NOVA )
                {
                    shake( 0.6f, 0.3f, 0.35f );
                    if ( e.m_name == "secondlife" )
                    {
                        m_radio = T( "Das wäre es gewesen. Der Ersatzkern hat gezündet, noch einmal geht das nicht." );
                        m_radioFrom = "ORRIN";
                        m_radioT = 0;
                    }
                }
                else if ( e.m_type == EvE::EXPLODE && e.m_a >= 2 ) shake( 0.35f, 0.15f, 0.2f );
                else if ( e.m_type == EvE::PICKUP && e.m_name == "cube" )
                {
                    m_radio = T( "Logkristall geborgen." );
                    m_radioFrom = "ORRIN";
                    m_radioT = 0;
                }
                else if ( e.m_type == EvE::PICKUP && e.m_name == "key" )
                {
                    m_radio = T( "Ein Peilsignal ... da draußen ist etwas, das auf keiner Karte steht." );
                    m_radioFrom = "ORRIN";
                    m_radioT = 0;
                }
                else if ( e.m_type == EvE::PICKUP && e.m_name == "plan" )
                {
                    m_radio = T( "Bauplan gesichert. Quill wird sich freuen." );
                    m_radioFrom = "ORRIN";
                    m_radioT = 0;
                }
            }
            m_acc -= Dt;
            ++steps;
        }
        if ( steps >= 5 ) m_acc = 0;
        if ( !m_in.scripted() && !m_replayEnd ) moved = std::max( 0.0f, steps * Dt + m_acc - start );
        noteSeen();
        m_introT += dt;
        m_radioT += dt;
        // A call stays on screen while its voice speaks.
        if ( m_audio.speaking() ) m_radioT = std::min( m_radioT, callTime() - 1.0f );
        // The music follows the field: its quiet layer while little happens, the full piece in a fight.
        {
            int enemies = 0, shots = 0;
            for ( const Enemy &e : m_world.m_enemies )
                if ( !e.m_dead && !e.m_gone && e.m_entered && e.m_def->m_kind != EnemyKindE::OBSTACLE && !e.m_def->m_scenery )
                    ++enemies;
            for ( const Bullet &b : m_world.m_bullets )
                if ( !b.m_player ) ++shots;
            float x = m_world.boss() >= 0 ? 1.0f : clampf( enemies / 7.0f + shots / 40.0f, 0.0f, 1.0f );
            m_audio.intensity( 0.25f + 0.75f * x );
        }
        if ( m_themeT > 0 )
        {
            float before = m_themeT;
            m_themeT = std::max( 0.0f, m_themeT - dt * 1.6f );
            if ( before > 0.5f && m_themeT <= 0.5f && !m_themeNext.empty() && m_world.m_level )
            {
                m_view.setTheme( m_cat, m_themeNext, m_world.m_level->m_seed + 17u );
                m_themeNext.clear();
            }
        }
        if ( m_rumbleT > 0 )
        {
            m_rumbleT -= dt;
            if ( m_rumbleT > 0 )
                rumble::set( m_rumbleLow, m_rumbleHigh );
            else
            {
                rumble::stop();
                m_rumbleLow = m_rumbleHigh = 0.0f;
            }
        }
        if ( m_warnT > 0 ) m_warnT -= dt;
    }
    // A replay runs to its last step (the outro is in it), then back to the list.
    if ( m_replaying )
    {
        if ( m_replayEnd && !m_paused )
        {
            m_outroT = std::max( m_outroT, 0.0f ) + dt;
            // Over: a short fade, or any key at once.
            if ( m_outroT > 1.5f || m_in.accept() || m_in.back() || m_in.pause() )
            {
                stopReplay();
                return;
            }
        }
        else
            m_outroT = -1;
    }
    // The end of the mission: a fade, then what follows.
    else if ( m_outroT < 0 && ( m_world.finished() || m_world.failed() ) )
    {
        m_outroT = 0;
        m_won = m_world.finished();
    }
    if ( m_outroT >= 0 && !m_paused && !m_replaying )
    {
        m_outroT += m_in.scripted() ? 0.5f : dt;
        if ( !m_won && m_mode == ModeE::ARCADE && !m_survival && m_outroT > 0.8f )
        {
            m_outroT = -1;
            m_world.m_failed = true;
            go( ScreenE::CONTINUE );
            return;
        }
        if ( m_outroT > 2.2f )
        {
            m_outroT = -1;
            endMission( m_won );
            return;
        }
    }
    m_view.m_fade = m_introT < 0.6f ? 1.0f - m_introT / 0.6f : m_outroT > 0.8f ? std::min( 1.0f, ( m_outroT - 0.8f ) / 1.2f ) : 0.0f;
    if ( m_replaying && !m_paused && m_in.other() )
    {
        m_replaySpeed = m_replaySpeed >= 4 ? 1 : m_replaySpeed * 2;
        m_audio.play( SfxE::MOVE );
    }
    // The screen may show more pictures than the game makes steps: what moves is drawn between the last two steps.
    // At a replay's end no step follows any more: the picture arrives at the last one.
    const float  part = m_replayEnd && m_replaying ? 1.0f : m_acc / Dt;
    const World &shown = m_motion.at( m_world, part );
    placeGhost( part );
    m_view.update( shown, moved );
    m_view.draw( shown, m_cat );
    m_view.present( { 0, 0, (float)GetScreenWidth(), (float)GetScreenHeight() } );
    if ( m_themeT > 0 )
    {
        float a = ( 1.0f - std::fabs( m_themeT - 0.5f ) * 2.0f ) * ( m_set.m_softFlash ? 0.85f : 1.0f );
        // Dimmed flashes turn the white-out into a fade through dark blue.
        Color c = m_set.m_softFlash ? Color{ 10, 20, 40, 255 } : Color{ 235, 245, 255, 255 };
        c.a = (unsigned char)( 255 * clampf( a, 0, 1 ) );
        DrawRectangle( 0, 0, GetScreenWidth(), GetScreenHeight(), c );
    }
    hud( shown );
    if ( m_paused ) pauseMenu( dt );
}

void App::retryBoss()
{
    // Back to the moment the boss came, with full armour, shield and energy; what was earned before stays (the
    // World's part is the replay's too).
    if ( !m_replaying ) m_rec.mark( ReplayMarkE::RETRY );
    restoreBoss( m_world, m_bossSave );
    m_motion.reset();
    ++m_bossTries;
    m_bossHit = false;
    m_view.reset();
    m_acc = 0;
    m_paused = false;
    m_radio.clear();
    m_warnT = 0;
    m_themeT = 0;
    m_introT = 10.0f;
    m_outroT = -1;
    int ep = m_world.m_level ? m_world.m_level->m_episode : 0;
    bool last = m_mode == ModeE::CAMPAIGN && endsEpisode();
    m_audio.music( m_mode == ModeE::CAMPAIGN ? bossMusic( ep, last ) : "boss" );
    m_screen = ScreenE::PLAY;
    m_t = 0;
}

void App::photoMode( float dt )
{
    // The stick or the arrows pan, fire zooms in, focus zooms out, Tab / Y saves a picture without anything over it,
    // Esc / B goes back to the pause.
    PlayerInput in = m_in.player( 0, 1, nullptr, false );
    float       zoom = in.m_fire ? -1.0f : in.m_focus ? 1.0f : 0.0f;
    m_photoHalfH = clampf( m_photoHalfH * ( 1.0f + zoom * dt * 1.2f ), 70.0f, m_viewHalfH );
    float speed = m_photoHalfH * 1.2f * dt;
    m_photoCenter.x = clampf( m_photoCenter.x + in.m_x * speed, 0.0f, FieldW );
    m_photoCenter.y = clampf( m_photoCenter.y + in.m_y * speed, 0.0f, FieldH );
    m_view.setView( m_photoCenter, m_photoHalfH );
    const World &shown = m_motion.at( m_world, m_acc / Dt );
    m_view.update( shown, 0.0f );
    m_view.draw( shown, m_cat );
    m_view.present( { 0, 0, (float)GetScreenWidth(), (float)GetScreenHeight() } );
    bool shot = m_in.other();
    if ( shot )
    {
        // The picture as it is now, before the hint is drawn over it.
        saveScreen( userDir() + "shots/zenith_photo_" + std::to_string( (long long)( GetTime() * 1000 ) ) + ".png" );
        m_audio.play( SfxE::CUBE );
        m_photoMsgT = 2.0f;
    }
    m_photoMsgT = std::max( 0.0f, m_photoMsgT - dt );
    float k = ui::k();
    if ( m_photoMsgT > 0.0f )
        ui::text( "Bild gespeichert", GetScreenWidth() * 0.5f, 40 * k, 30, ui::Good, ui::AlignE::CENTER );
    else
        hints( "Stick/Pfeile: schwenken    Feuer / Fokus: zoomen    Tab / Y: Bild speichern    Esc / B: zurück" );
    if ( m_in.back() )
    {
        m_view.setView( m_viewCenter, m_viewHalfH );
        m_photo = false;
        m_paused = true;
    }
}

void App::pauseMenu( float dt )
{
    (void)dt;
    if ( m_rumbleT > 0 )
    {
        rumble::stop();
        m_rumbleT = 0.0f;
    }
    float k = ui::k(), W = (float)GetScreenWidth(), H = (float)GetScreenHeight();
    DrawRectangle( 0, 0, (int)W, (int)H, { 0, 0, 0, 140 } );
    ui::text( "PAUSE", W * 0.5f, H * 0.25f, 72, WHITE, ui::AlignE::CENTER );
    std::vector<std::string> items = { "Weiter", "Optionen", m_replaying ? "Wiederholung beenden" : m_mode == ModeE::CAMPAIGN ? "Einsatz abbrechen"
                                                               : m_mode != ModeE::EXPEDITION ? "Spiel beenden" : m_expGiveUp ? "Wirklich aufgeben?" : "Expedition aufgeben",
                                       "Fotomodus" };
    ui::panel( { W * 0.5f - 320 * k, H * 0.38f - 30 * k, 640 * k, 300 * k } );
    int c = menu( items, W * 0.5f, H * 0.38f, 560 * k, m_pauseSel, 36, nullptr, true );
    if ( m_mode == ModeE::EXPEDITION )
    {
        // What the ship carries by now, below the choices; giving up ends the whole run and is asked twice.
        float bw = 640 * k, by = H * 0.38f + 286 * k;
        for ( int i = 0; i < m_players; ++i )
        {
            Rectangle r = { m_players > 1 ? W * 0.5f - bw - 8 * k + i * ( bw + 16 * k ) : W * 0.5f - bw * 0.5f, by, bw, 170 * k };
            ui::panel( r );
            ui::text( m_players > 1 ? std::string( T( "Umbauten" ) ) + "  ·  " + tf( "Pilot %d", i + 1 ) : std::string( T( "Umbauten" ) ), r.x + 24 * k, r.y + 14 * k, 22, ui::Accent );
            drawRefits( m_world.m_players[i].m_perks, { r.x + 24 * k, r.y + 48 * k, bw - 48 * k, 112 * k } );
        }
        if ( m_pauseSel != 2 ) m_expGiveUp = false;
        if ( c == 2 && !m_replaying && !m_expGiveUp )
        {
            m_expGiveUp = true;
            return;
        }
    }
    if ( c == 0 || m_in.back() )
    {
        m_paused = false;
        m_expGiveUp = false;
        m_t = 0.0f;
    }
    else if ( c == 1 )
    {
        m_back = ScreenE::PLAY;
        m_screen = ScreenE::OPTIONS;
        m_sel = 0;
    }
    else if ( c == 3 )
    {
        // The photo mode: the view as it is, to pan and zoom from.
        m_photo = true;
        m_viewCenter = m_photoCenter = m_view.viewCenter();
        m_viewHalfH = m_photoHalfH = m_view.viewHalfH();
        m_photoMsgT = 0.0f;
    }
    else if ( c == 2 && m_replaying )
    {
        m_paused = false;
        stopReplay();
    }
    else if ( c == 2 )
    {
        m_paused = false;
        logMission( "abort" );
        saveReplay( false );
        if ( m_mode == ModeE::EXPEDITION )
        {
            m_expGiveUp = false;
            m_prof.m_kills += m_world.m_stats.m_kills;
            countMission( false );
            endStretch( false );
            return;
        }
        if ( m_school )
        {
            m_school = m_practice = false;
            newDemo();
            go( ScreenE::MAIN );
        }
        else if ( m_practice )
        {
            m_practiceStep = 1;
            go( m_editing ? ScreenE::EDITOR : ScreenE::PRACTICE );
        }
        else if ( m_mode == ModeE::CAMPAIGN )
            go( ScreenE::PLAN );
        else
        {
            // An arcade game given up still counts: a good score gets its name.
            for ( int i = 0; i < m_players; ++i ) m_score[i] = m_world.m_players[i].m_score;
            m_scoreKey = diffKey();
            m_name = "PILOT";
            m_nameCursor = 0;
            newDemo();
            go( m_prof.place( m_scoreKey, m_score[0] + ( m_players > 1 ? m_score[1] : 0 ) ) >= 0 ? ScreenE::NAME : ScreenE::MAIN );
        }
    }
}

}   // namespace zenith

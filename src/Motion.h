/**
 * @file Motion.h
 * @brief The field between two steps. The World goes on in steps of a sixtieth of a second; a screen of 90, 120 or
 *        144 pictures a second falls between them. This keeps where everything was before the last step and gives a
 *        copy of the World to draw in which all that moves stands on its way from there to where it is now. The World
 *        itself only gets numbers on its shots, lasers and pickups to know them again; what it does never changes.
 * @author Rene Weller
 */
#pragma once

#include "Sim.h"

#include <cstdint>
#include <utility>
#include <vector>

namespace zenith
{

/** @brief The World as it is drawn between two of its steps. */
class Motion
{
public:
    /** @brief Forgets the last step (a new mission, a fight begun again): the next picture shows the World as it is. */
    void reset();

    /**
     * @brief Keeps where everything is; to be called right before every World::step.
     * @param[in,out] w  the World (its shots, lasers and pickups are numbered, nothing else changes)
     */
    void keep( World &w );

    /**
     * @brief The World to draw.
     *
     * Nothing is blended over a jump: a blinker's leap, a pilot's return, a World put back to an earlier moment. What
     * was born in the last step stands where it appeared (a shot comes out of its muzzle), what is gone is gone.
     * @param[in] w     the World after its last step
     * @param[in] part  how much of the next step has passed, 0..1: 0 shows the step before, 1 the World as it is
     * @return the copy to draw, good until the next call
     */
    const World &at( const World &w, float part );

    /** @return whether an enemy (by its place in the World's list) jumped in the last step (after at(); the tests) */
    bool jumped( size_t enemy ) const { return enemy < m_enemies.size() && m_enemies[enemy].m_jump; }

private:
    /** @brief What of an enemy is blended. */
    struct EnemyPose
    {
        int     m_id = 0, m_hop = 0;
        Vector2 m_pos = { 0, 0 };
        float   m_face = 0.0f, m_head = 0.0f, m_bank = 0.0f, m_lift = 0.0f, m_rise = 0.0f;
    };
    /** @brief A shot, a laser or a pickup: its number, its place, a time (its age) and a turn (a laser's). */
    struct ThingPose
    {
        uint32_t m_tag = 0;
        Vector2  m_pos = { 0, 0 };
        float    m_t = 0.0f, m_dir = 0.0f;
    };
    /** @brief A pilot and the sidekicks. */
    struct PilotPose
    {
        bool               m_flies = false;
        Vector2            m_pos = { 0, 0 }, m_vel = { 0, 0 };
        float              m_bank = 0.0f;
        const SidekickDef *m_def[2] = { nullptr, nullptr };
        Vector2            m_side[2] = { { 0, 0 }, { 0, 0 } };
    };
    /** @brief Where something comes from and where it is now. */
    struct EnemyWay
    {
        EnemyPose m_a, m_b;
        bool      m_jump = false;
    };
    struct ThingWay
    {
        ThingPose m_a, m_b;
    };

    /** @brief Pairs what was kept with what the World holds now (once a step). */
    void pair( const World &w );

    World m_drawn;                     ///< the copy handed out
    bool  m_stale = true;              ///< a step was made since the copy
    bool  m_kept = false;              ///< something was kept since the last reset()
    float m_clock = 0.0f;              ///< the World's clock when it was kept
    uint32_t m_tags = 0;               ///< the last number given

    // Before the last step.
    std::vector<EnemyPose> m_wasEnemy;
    std::vector<ThingPose> m_wasShot, m_wasLaser, m_wasPickup;
    PilotPose              m_wasPilot[2];
    double                 m_wasScroll = 0.0;
    float                  m_wasBoss = 0.0f;

    // From there to now, in the order of the World's lists.
    std::vector<EnemyWay>             m_enemies;
    std::vector<ThingWay>             m_shots, m_lasers, m_pickups;
    std::vector<std::pair<int, int>>  m_bonds;     ///< the enemies a bond's ends are on (-1: none found)
    PilotPose                         m_pilotA[2], m_pilotB[2];
    std::vector<std::pair<int, Vector2>> m_beams[2];   ///< each beam: what carries it (0 the ship, 1 and 2 the
                                                       ///< sidekicks) and its muzzle
    std::vector<float>                m_plans;     ///< the ground's plans: how far down they are now
    double                            m_scrollA = 0.0, m_scrollB = 0.0;
    float                             m_ride = 0.0f;   ///< how far the ground's plans came down in the last step
    float                             m_bossA = 0.0f, m_bossB = 0.0f;
};

}   // namespace zenith

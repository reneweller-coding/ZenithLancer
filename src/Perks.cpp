/**
 * @file Perks.cpp
 * @brief The expedition's refits: their table and their text form.
 * @author Rene Weller
 */
#include "Perks.h"

#include <algorithm>
#include <cstdlib>

namespace zenith
{

namespace
{

constexpr PerkDef Table[PerkCount] = {
    { PerkE::CALIBRATED, "calibrated", 0, 3, PerkNeedE::NONE, "Kalibrierung", "Alle Waffen richten 12 % mehr Schaden an." },
    { PerkE::COOLANT, "coolant", 0, 2, PerkNeedE::ENERGY, "Kühlkreislauf", "Deine Kanonen brauchen 25 % weniger Energie." },
    { PerkE::REARLOAD, "rearload", 0, 2, PerkNeedE::REAR, "Heckladung", "Die Heckwaffe richtet 40 % mehr Schaden an." },
    { PerkE::WINGMEN, "wingmen", 0, 2, PerkNeedE::SIDEKICK, "Eingespielt", "Die Begleiter feuern und laden 35 % schneller." },
    { PerkE::TRACTOR, "tractor", 0, 1, PerkNeedE::NONE, "Traktorstrahl", "Fundstücke kommen von weit her zu dir geflogen." },
    { PerkE::SALVAGE, "salvage", 0, 2, PerkNeedE::NONE, "Bergungsrecht", "Abschüsse und Fundstücke bringen 30 % mehr Kredite." },
    { PerkE::PLATING, "plating", 0, 3, PerkNeedE::NONE, "Zusatzplatten", "Der Rumpf trägt 20 % mehr Panzerung." },
    { PerkE::CAPACITOR, "capacitor", 0, 2, PerkNeedE::SHIELD, "Kondensator", "Der Schild fasst 40 % mehr." },
    { PerkE::QUICKSHIELD, "quickshield", 0, 1, PerkNeedE::SHIELD, "Schnellader",
      "Nach einem Treffer lädt der Schild in der halben Zeit wieder, und doppelt so schnell." },

    { PerkE::PIERCE, "pierce", 1, 2, PerkNeedE::NONE, "Durchschlag",
      "Frontschüsse durchschlagen einen Gegner mehr. Strahlen gehen ganz hindurch, Blitze springen weiter." },
    { PerkE::ARC, "arc", 1, 2, PerkNeedE::NONE, "Überschlag", "Jeder Abschuss schickt einen Blitz in den nächsten Gegner." },
    { PerkE::SACRIFICE, "sacrifice", 1, 2, PerkNeedE::NONE, "Opferplatte", "Der erste Treffer in jedem Abschnitt prallt ab." },
    { PerkE::PATCH, "patch", 1, 2, PerkNeedE::NONE, "Flickgeld", "Jede eingesammelte Münze flickt den Rumpf um 2 %." },
    { PerkE::HAIRLINE, "hairline", 1, 1, PerkNeedE::NONE, "Haarscharf", "Jeder Streifschuss lädt Schild und Generator auf." },
    { PerkE::VOLATILE, "volatile", 1, 2, PerkNeedE::NONE, "Zündstoff",
      "Abgeschossene Gegner explodieren und reißen mit, was neben ihnen fliegt." },
    { PerkE::STEADY, "steady", 1, 1, PerkNeedE::NONE, "Ruhige Hand", "Im langsamen Flug richten alle Waffen 35 % mehr Schaden an." },
    { PerkE::FEVER, "fever", 1, 1, PerkNeedE::NONE, "Jagdfieber",
      "Jeder Abschuss der Kette gibt allen Waffen 1 % mehr Schaden, bis zu 40 %." },
    { PerkE::SPARE, "spare", 1, 2, PerkNeedE::SPECIAL, "Reservezünder", "Die Spezialwaffe hat in jedem Abschnitt zwei Ladungen mehr." },
    { PerkE::BIGGAME, "biggame", 1, 2, PerkNeedE::NONE, "Großwild", "Bosse und Bauteile nehmen 30 % mehr Schaden." },
    { PerkE::SHOCKWAVE, "shockwave", 1, 1, PerkNeedE::NONE, "Druckwelle",
      "Trifft dich etwas in die Panzerung, fegt eine Welle alle Kugeln in der Nähe weg." },
    { PerkE::LASTSTAND, "laststand", 1, 1, PerkNeedE::NONE, "Rücken zur Wand",
      "Unter 40 % Panzerung richten alle Waffen 50 % mehr Schaden an." },

    { PerkE::SECONDLIFE, "secondlife", 2, 1, PerkNeedE::NONE, "Zweites Leben",
      "Der erste Abschuss ist keiner: Das Schiff fliegt mit halber Panzerung weiter. Danach ist der Umbau verbraucht." },
    { PerkE::REBOUND, "rebound", 2, 1, PerkNeedE::SHIELD, "Rückwurf",
      "Jede Kugel, die der Schild ganz auffängt, fliegt als Suchgeschoss zurück." },
    { PerkE::ECHO, "echo", 2, 1, PerkNeedE::NONE, "Nachhall", "Jede dritte Salve der Frontkanone feuert doppelt, ohne Energie zu kosten." },
    { PerkE::SATELLITES, "satellites", 2, 1, PerkNeedE::NONE, "Trabanten",
      "Drei Trabanten umkreisen dein Schiff, schlucken Kugeln und rammen Gegner." },
};

/** @return whether every entry stands at its refit's place */
constexpr bool inOrder()
{
    for ( int i = 0; i < PerkCount; ++i )
        if ( (int)Table[i].m_id != i ) return false;
    return true;
}
static_assert( inOrder(), "the refits' table follows PerkE" );

}   // namespace

const PerkDef &perkDef( PerkE id ) { return Table[std::clamp( (int)id, 0, PerkCount - 1 )]; }

std::string perkText( const PerkSet &s )
{
    std::string out;
    for ( int i = 0; i < PerkCount; ++i )
        if ( s[(size_t)i] > 0 ) out += ( out.empty() ? "" : "," ) + std::string( Table[i].m_name ) + ":" + std::to_string( (int)s[(size_t)i] );
    return out.empty() ? "-" : out;
}

PerkSet readPerks( const std::string &text )
{
    PerkSet out = {};
    for ( size_t a = 0; a < text.size(); )
    {
        size_t      b = std::min( text.find( ',', a ), text.size() );
        std::string one = text.substr( a, b - a );
        size_t      colon = one.find( ':' );
        std::string name = one.substr( 0, colon );
        int         n = colon == std::string::npos ? 1 : atoi( one.c_str() + colon + 1 );
        for ( int i = 0; i < PerkCount; ++i )
            if ( name == Table[i].m_name ) out[(size_t)i] = (uint8_t)std::clamp( n, 0, Table[i].m_max );
        a = b + 1;
    }
    return out;
}

int perkTotal( const PerkSet &s )
{
    int n = 0;
    for ( uint8_t v : s ) n += v;
    return n;
}

}   // namespace zenith

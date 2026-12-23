/**
 * @file Series.cpp
 * @brief What the other parts' folders tell.
 * @author Rene Weller
 */
#include "Series.h"

#include "Files.h"
#include "Part.h"

#include <cstdio>
#include <cstdlib>

namespace zenith
{

namespace
{

/**
 * @brief A number after a word at the start of a line of a text file.
 * @param[in] path  the file (opened for reading only)
 * @param[in] word  the word
 * @param[in] none  what to say when the file or the line is not there
 * @return the number
 */
int lineNumber( const std::string &path, const std::string &word, int none )
{
    FILE *f = fopen( path.c_str(), "rb" );
    if ( !f ) return none;
    // A profile is a few dozen kilobytes; whatever is longer is not one.
    std::string all( 1u << 20, '\0' );
    all.resize( fread( &all[0], 1, all.size(), f ) );
    fclose( f );
    std::string key = word + " ";
    for ( size_t a = 0; a < all.size(); )
    {
        size_t b = all.find( '\n', a );
        if ( b == std::string::npos ) b = all.size();
        if ( all.compare( a, key.size(), key ) == 0 )
        {
            const char *text = all.c_str() + a + key.size();
            char       *end = nullptr;
            long        v = strtol( text, &end, 10 );
            if ( end != text ) return (int)v;
        }
        a = b + 1;
    }
    return none;
}

}   // namespace

const std::vector<SeriesPart> &seriesParts()
{
    static const std::vector<SeriesPart> list = {
        { 1, "ZenithLancer", "Zenith Lancer" },
        { 2, "ZenithLancer2", "Zenith Lancer II: Nadir" },
    };
    return list;
}

const SeriesPart *seriesPart( int number )
{
    for ( const SeriesPart &p : seriesParts() )
        if ( p.m_number == number ) return &p;
    return nullptr;
}

bool campaignFinished( const std::string &dir )
{
    // The boss rush opens with the campaign's end and never closes again, so the copy kept beside the profile will do
    // when the profile itself is damaged.
    for ( const char *file : { "profile.txt", "profile.txt.bak" } )
        if ( lineNumber( dir + file, "bossrush", 0 ) == 1 ) return true;
    return lineNumber( dir + "feats.txt", "campaign_diff", -1 ) >= 0;
}

std::vector<int> finishedParts()
{
    std::vector<int> out;
    for ( const SeriesPart &p : seriesParts() )
        if ( p.m_number != part::Number && campaignFinished( siblingDir( p.m_program ) ) ) out.push_back( p.m_number );
    return out;
}

}   // namespace zenith

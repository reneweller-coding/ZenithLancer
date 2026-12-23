/**
 * @file Series.h
 * @brief The other parts of the series on this machine: their players' folders lie beside this one's, and who has
 *        finished a part's campaign gets something small in the others (a paint, a little start money). The folders
 *        of the other parts are only ever read; one that is missing or damaged says nothing.
 * @author Rene Weller
 */
#pragma once

#include <string>
#include <vector>

namespace zenith
{

/** @brief A part of the series. */
struct SeriesPart
{
    int         m_number;
    const char *m_program;   ///< its player's folder (part::Program there)
    const char *m_title;     ///< its name, the same in both languages
};

/** @return the parts, the first to the last */
const std::vector<SeriesPart> &seriesParts();

/**
 * @brief A part by its number.
 * @param[in] number  the number
 * @return it (nullptr if there is none)
 */
const SeriesPart *seriesPart( int number );

/**
 * @brief Whether a player's folder tells of a finished campaign: the profile's boss rush is open, or the counters know
 *        the difficulty it was finished on. Reads only.
 * @param[in] dir  the folder, with a slash at its end
 * @return true if it does (false for no folder, no files, files that make no sense)
 */
bool campaignFinished( const std::string &dir );

/** @return the numbers of the other parts whose campaign was finished on this machine */
std::vector<int> finishedParts();

}   // namespace zenith

/**
 * @file Files.h
 * @brief The player's files: their folder (%APPDATA%/<part::Program> on Windows, $XDG_DATA_HOME or ~/.local/share/<part::Program>
 *        elsewhere, so Steam can keep it and a reinstall leaves it alone), and writing a file whole or not at all
 *        (into a .tmp beside it, then over it; the one before kept as .bak).
 * @author Rene Weller
 */
#pragma once

#include <cstdio>
#include <string>

namespace zenith
{

/**
 * @brief The player's folder, made if missing; 
 * @return the folder, with a slash at its end
 */
std::string userDir();

/**
 * @brief The player's folder of another part of the series, beside this one's (also when a test keeps its folder
 *        elsewhere). It is not made and may not be there; nobody writes into it.
 * @param[in] program  the other part's part::Program
 * @return the folder, with a slash at its end
 */
std::string siblingDir( const std::string &program );

/**
 * @brief Begins writing a file safely.
 * @param[in] path  the file
 * @return a file to write into (nullptr if it cannot be opened)
 */
FILE *beginWrite( const std::string &path );

/**
 * @brief Where screenshots go (made if missing): "shots" in the player's folder.
 * @return the folder, with a slash at its end
 */
std::string photoDir();

/**
 * @brief Ends it: closes the file and puts it in place of the old one (kept as .bak).
 * @param[in] f     what beginWrite gave
 * @param[in] path  the file
 * @return whether all of it was written
 */
bool endWrite( FILE *f, const std::string &path );

}   // namespace zenith

/**
 * @file pickleException.h
 * @brief Exception types and helpers used by pickle.h.
 *
 * @author Usama Azad
 *
 * Copyright (c) 2020-2021 Usama Azad. Licensed under the MIT License (see LICENSE).
 * SPDX-License-Identifier: MIT
 *
 * This is not a C/C++ standard header.
 */

#ifndef PICKLE_EXCEPTION_H
#define PICKLE_EXCEPTION_H

#ifdef __cplusplus

#include <stdexcept>
#include <string>

/** Thrown when the file name contains a '.' or '*' (pass the name without extension). */
class file_name_error : public std::runtime_error
{
public:
    file_name_error()
        : std::runtime_error("File name is invalid: please enter only the file name, without an extension.") {}
};

/** Thrown when the file cannot be opened (missing, or no permission). */
class file_open_error : public std::runtime_error
{
public:
    file_open_error()
        : std::runtime_error("File could not be opened: check the file name and that it exists in the current working directory.") {}
};

/** Thrown when writing to the file fails (e.g. disk full). */
class file_write_error : public std::runtime_error
{
public:
    file_write_error()
        : std::runtime_error("Writing to the file failed.") {}
};

/** Thrown when reading fails or the file is smaller than the target object. */
class file_read_error : public std::runtime_error
{
public:
    file_read_error()
        : std::runtime_error("Reading from the file failed: the file is missing data or is smaller than the object being loaded.") {}
};

/** Returns true if @p filename is acceptable (contains no '.' or '*'). */
inline bool check_file_name(const std::string &filename)
{
    for (char c : filename)
        if (c == '.' || c == '*')
            return false;
    return true;
}

#endif // __cplusplus
#endif // PICKLE_EXCEPTION_H

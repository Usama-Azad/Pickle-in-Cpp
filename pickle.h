/**
 * @file pickle.h
 * @brief Header-only binary save/load of plain C++ objects and arrays.
 * @version 1.1.0
 *
 * @author Usama Azad
 *
 * Copyright (c) 2020-2021 Usama Azad. Licensed under the MIT License (see LICENSE).
 * SPDX-License-Identifier: MIT
 *
 * Objects are written as their raw bytes, so only trivially copyable types
 * (ints, floats, plain structs, std::array of those, ...) are supported.
 * Types that own heap memory (std::string, std::vector, raw pointers) are
 * rejected at compile time. Files are only guaranteed to load on the same
 * platform / compiler / ABI that wrote them.
 *
 * Functions: dump(), load(), dumps(), loads()
 */

#ifndef PICKLE_H
#define PICKLE_H

#ifdef __cplusplus

#include "pickleException.h"

#include <cstddef>
#include <fstream>
#include <string>
#include <type_traits>

/** Namespace of the Pickle class. */
namespace usa
{

    /**
     * Saves objects to, and loads them from, binary files.
     *
     * File names are given WITHOUT an extension; ".bin" is appended.
     * All functions throw (see pickleException.h):
     *   file_name_error  - name contains '.' or '*'
     *   file_open_error  - file could not be opened
     *   file_write_error - write failed
     *   file_read_error  - read failed or file too short
     */
    class Pickle
    {
    public:
        /** Writes @p obj to "<filename>.bin", replacing any existing file. */
        template <typename T>
        void dump(const std::string &filename, const T &obj)
        {
            static_assert(std::is_trivially_copyable<T>::value,
                          "Pickle can only store trivially copyable types (no std::string, std::vector or pointers).");

            std::ofstream fout = open_out(filename);
            fout.write(reinterpret_cast<const char *>(&obj), sizeof(obj));
            finish_out(fout);
        }

        /** Reads "<filename>.bin" into @p obj. */
        template <typename T>
        void load(const std::string &filename, T &obj)
        {
            static_assert(std::is_trivially_copyable<T>::value,
                          "Pickle can only load trivially copyable types (no std::string, std::vector or pointers).");

            std::ifstream fin = open_in(filename);
            fin.read(reinterpret_cast<char *>(&obj), sizeof(obj));
            if (!fin)
                throw file_read_error();
        }

        /** Writes every element of the C array @p arr to "<filename>.bin", replacing any existing file. */
        template <typename T, std::size_t n>
        void dumps(const std::string &filename, const T (&arr)[n])
        {
            static_assert(std::is_trivially_copyable<T>::value,
                          "Pickle can only store trivially copyable types (no std::string, std::vector or pointers).");

            std::ofstream fout = open_out(filename);
            fout.write(reinterpret_cast<const char *>(arr), sizeof(arr));
            finish_out(fout);
        }

        /** Reads "<filename>.bin" into the C array @p arr. */
        template <typename T, std::size_t n>
        void loads(const std::string &filename, T (&arr)[n])
        {
            static_assert(std::is_trivially_copyable<T>::value,
                          "Pickle can only load trivially copyable types (no std::string, std::vector or pointers).");

            std::ifstream fin = open_in(filename);
            fin.read(reinterpret_cast<char *>(arr), sizeof(arr));
            if (!fin)
                throw file_read_error();
        }

    private:
        static std::ofstream open_out(const std::string &filename)
        {
            if (!check_file_name(filename))
                throw file_name_error();

            std::ofstream fout(filename + ".bin", std::ios::binary | std::ios::trunc);
            if (!fout.is_open())
                throw file_open_error();
            return fout;
        }

        static void finish_out(std::ofstream &fout)
        {
            fout.close();
            if (fout.fail())
                throw file_write_error();
        }

        static std::ifstream open_in(const std::string &filename)
        {
            if (!check_file_name(filename))
                throw file_name_error();

            std::ifstream fin(filename + ".bin", std::ios::binary);
            if (!fin.is_open())
                throw file_open_error();
            return fin;
        }
    };

} // namespace usa

#endif // __cplusplus
#endif // PICKLE_H

/*
 * Copyright (c) 2018-2019, Intel Corporation
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 *  * Redistributions of source code must retain the above copyright notice,
 *    this list of conditions and the following disclaimer.
 *  * Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *  * Neither the name of Intel Corporation nor the names of its contributors
 *    may be used to endorse or promote products derived from this software
 *    without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 */

#include <algorithm>
#include <array>
#include <iostream>
#include <vector>

#include "gtest/gtest.h"
#include "hs.h"
#include "config.h"
#include "test_util.h"

using namespace std;

TEST(LogicalCombination, SingleComb1) {
    hs_database_t *db = nullptr;
    hs_compile_error_t *compile_err = nullptr;
    CallBackContext c;
    string data = "abcdefxxfoobarrrghabcxdefxteakettleeeeexxxxijklmxxdef";
    const char *expr[] = {"abc", "def", "foobar.*gh", "teakettle{4,10}",
                          "ijkl[mMn]", "(101 & 102 & 103) | (104 & !105)"};
    const unsigned flags[] = {0, 0, 0, 0, 0, HS_FLAG_COMBINATION};
    const unsigned ids[] = {101, 102, 103, 104, 105, 1001};
    hs_error_t err = hs_compile_multi(expr, flags, ids, 6, HS_MODE_NOSTREAM,
                                      nullptr, &db, &compile_err);

    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_TRUE(db != nullptr);

    hs_scratch_t *scratch = nullptr;
    err = hs_alloc_scratch(db, &scratch);
    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_TRUE(scratch != nullptr);

    c.halt = 0;
    err = hs_scan(db, data.c_str(), data.size(), 0, scratch, record_cb,
                  reinterpret_cast<void *>(&c));
    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_EQ(16U, c.matches.size());
    ASSERT_EQ(MatchRecord(3, 101), c.matches[0]);
    ASSERT_EQ(MatchRecord(6, 102), c.matches[1]);
    ASSERT_EQ(MatchRecord(18, 103), c.matches[2]);
    ASSERT_EQ(MatchRecord(18, 1001), c.matches[3]);
    ASSERT_EQ(MatchRecord(21, 101), c.matches[4]);
    ASSERT_EQ(MatchRecord(21, 1001), c.matches[5]);
    ASSERT_EQ(MatchRecord(25, 102), c.matches[6]);
    ASSERT_EQ(MatchRecord(25, 1001), c.matches[7]);
    ASSERT_EQ(MatchRecord(38, 104), c.matches[8]);
    ASSERT_EQ(MatchRecord(38, 1001), c.matches[9]);
    ASSERT_EQ(MatchRecord(39, 104), c.matches[10]);
    ASSERT_EQ(MatchRecord(39, 1001), c.matches[11]);
    ASSERT_EQ(MatchRecord(48, 105), c.matches[12]);
    ASSERT_EQ(MatchRecord(48, 1001), c.matches[13]);
    ASSERT_EQ(MatchRecord(53, 102), c.matches[14]);
    ASSERT_EQ(MatchRecord(53, 1001), c.matches[15]);

    hs_free_database(db);
    err = hs_free_scratch(scratch);
    ASSERT_EQ(HS_SUCCESS, err);
}

TEST(LogicalCombination, SingleCombQuietSub1) {
    hs_database_t *db = nullptr;
    hs_compile_error_t *compile_err = nullptr;
    CallBackContext c;
    string data = "abcdefxxfoobarrrghabcxdefxteakettleeeeexxxxijklmxxdef";
    const char *expr[] = {"abc", "def", "foobar.*gh", "teakettle{4,10}",
                          "ijkl[mMn]", "(101 & 102 & 103) | (104 & !105)"};
    const unsigned flags[] = {HS_FLAG_QUIET, HS_FLAG_QUIET, HS_FLAG_QUIET,
                        HS_FLAG_QUIET, 0, HS_FLAG_COMBINATION};
    const unsigned ids[] = {101, 102, 103, 104, 105, 1001};
    hs_error_t err = hs_compile_multi(expr, flags, ids, 6, HS_MODE_NOSTREAM,
                                      nullptr, &db, &compile_err);

    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_TRUE(db != nullptr);

    hs_scratch_t *scratch = nullptr;
    err = hs_alloc_scratch(db, &scratch);
    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_TRUE(scratch != nullptr);

    c.halt = 0;
    err = hs_scan(db, data.c_str(), data.size(), 0, scratch, record_cb,
                  reinterpret_cast<void *>(&c));
    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_EQ(8U, c.matches.size());
    ASSERT_EQ(MatchRecord(18, 1001), c.matches[0]);
    ASSERT_EQ(MatchRecord(21, 1001), c.matches[1]);
    ASSERT_EQ(MatchRecord(25, 1001), c.matches[2]);
    ASSERT_EQ(MatchRecord(38, 1001), c.matches[3]);
    ASSERT_EQ(MatchRecord(39, 1001), c.matches[4]);
    ASSERT_EQ(MatchRecord(48, 105), c.matches[5]);
    ASSERT_EQ(MatchRecord(48, 1001), c.matches[6]);
    ASSERT_EQ(MatchRecord(53, 1001), c.matches[7]);

    hs_free_database(db);
    err = hs_free_scratch(scratch);
    ASSERT_EQ(HS_SUCCESS, err);
}

TEST(LogicalCombination, MultiCombQuietSub1) {
    hs_database_t *db = nullptr;
    hs_compile_error_t *compile_err = nullptr;
    CallBackContext c;
    string data = "abcdefxxfoobarrrghabcxdefxteakettleeeeexxxxijklmxxdef";
    const char *expr[] = {"abc", "def", "foobar.*gh", "teakettle{4,10}",
                          "ijkl[mMn]", "(101 & 102 & 103) | (104 & !105)",
                          "!101 & 102", "!(!101 | 102)", "101 & !102"};
    const unsigned flags[] = {HS_FLAG_QUIET, HS_FLAG_QUIET, HS_FLAG_QUIET,
                        HS_FLAG_QUIET, 0, HS_FLAG_COMBINATION,
                        HS_FLAG_COMBINATION, HS_FLAG_COMBINATION,
                        HS_FLAG_COMBINATION};
    const unsigned ids[] = {101, 102, 103, 104, 105, 1001, 1002, 1003, 1004};
    hs_error_t err = hs_compile_multi(expr, flags, ids, 9, HS_MODE_NOSTREAM,
                                      nullptr, &db, &compile_err);

    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_TRUE(db != nullptr);

    hs_scratch_t *scratch = nullptr;
    err = hs_alloc_scratch(db, &scratch);
    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_TRUE(scratch != nullptr);

    c.halt = 0;
    err = hs_scan(db, data.c_str(), data.size(), 0, scratch, record_cb,
                  reinterpret_cast<void *>(&c));
    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_EQ(10U, c.matches.size());
    ASSERT_EQ(MatchRecord(3, 1003), c.matches[0]);
    ASSERT_EQ(MatchRecord(3, 1004), c.matches[1]);
    ASSERT_EQ(MatchRecord(18, 1001), c.matches[2]);
    ASSERT_EQ(MatchRecord(21, 1001), c.matches[3]);
    ASSERT_EQ(MatchRecord(25, 1001), c.matches[4]);
    ASSERT_EQ(MatchRecord(38, 1001), c.matches[5]);
    ASSERT_EQ(MatchRecord(39, 1001), c.matches[6]);
    ASSERT_EQ(MatchRecord(48, 105), c.matches[7]);
    ASSERT_EQ(MatchRecord(48, 1001), c.matches[8]);
    ASSERT_EQ(MatchRecord(53, 1001), c.matches[9]);

    hs_free_database(db);
    err = hs_free_scratch(scratch);
    ASSERT_EQ(HS_SUCCESS, err);
}

TEST(LogicalCombination, MultiHighlanderCombQuietSub1) {
    hs_database_t *db = nullptr;
    hs_compile_error_t *compile_err = nullptr;
    CallBackContext c;
    string data = "abcdefxxfoobarrrghabcxdefxteakettleeeeexxxxijklmxxdef";
    const char *expr[] = {"abc", "def", "foobar.*gh", "teakettle{4,10}",
                          "ijkl[mMn]", "(101 & 102 & 103) | (104 & !105)",
                          "!101 & 102", "!(!101 | 102)", "101 & !102"};
    const unsigned flags[] = {HS_FLAG_QUIET, HS_FLAG_QUIET, HS_FLAG_QUIET,
                        HS_FLAG_QUIET, 0,
                        HS_FLAG_COMBINATION | HS_FLAG_SINGLEMATCH,
                        HS_FLAG_COMBINATION,
                        HS_FLAG_COMBINATION | HS_FLAG_SINGLEMATCH,
                        HS_FLAG_COMBINATION | HS_FLAG_SINGLEMATCH};
    const unsigned ids[] = {101, 102, 103, 104, 105, 1001, 1002, 1003, 1004};
    hs_error_t err = hs_compile_multi(expr, flags, ids, 9, HS_MODE_NOSTREAM,
                                      nullptr, &db, &compile_err);

    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_TRUE(db != nullptr);

    hs_scratch_t *scratch = nullptr;
    err = hs_alloc_scratch(db, &scratch);
    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_TRUE(scratch != nullptr);

    c.halt = 0;
    err = hs_scan(db, data.c_str(), data.size(), 0, scratch, record_cb,
                  reinterpret_cast<void *>(&c));
    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_EQ(4U, c.matches.size());
    ASSERT_EQ(MatchRecord(3, 1003), c.matches[0]);
    ASSERT_EQ(MatchRecord(3, 1004), c.matches[1]);
    ASSERT_EQ(MatchRecord(18, 1001), c.matches[2]);
    ASSERT_EQ(MatchRecord(48, 105), c.matches[3]);

    hs_free_database(db);
    err = hs_free_scratch(scratch);
    ASSERT_EQ(HS_SUCCESS, err);
}

TEST(LogicalCombination, MultiQuietCombQuietSub1) {
    hs_database_t *db = nullptr;
    hs_compile_error_t *compile_err = nullptr;
    CallBackContext c;
    string data = "abcdefxxfoobarrrghabcxdefxteakettleeeeexxxxijklmxxdef";
    const char *expr[] = {"abc", "def", "foobar.*gh", "teakettle{4,10}",
                          "ijkl[mMn]", "(101 & 102 & 103) | (104 & !105)",
                          "!101 & 102", "!(!101 | 102)", "101 & !102"};
    const unsigned flags[] = {HS_FLAG_QUIET, HS_FLAG_QUIET, HS_FLAG_QUIET,
                        HS_FLAG_QUIET, 0, HS_FLAG_COMBINATION | HS_FLAG_QUIET,
                        HS_FLAG_COMBINATION, HS_FLAG_COMBINATION,
                        HS_FLAG_COMBINATION | HS_FLAG_QUIET};
    const unsigned ids[] = {101, 102, 103, 104, 105, 1001, 1002, 1003, 1004};
    hs_error_t err = hs_compile_multi(expr, flags, ids, 9, HS_MODE_NOSTREAM,
                                      nullptr, &db, &compile_err);

    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_TRUE(db != nullptr);

    hs_scratch_t *scratch = nullptr;
    err = hs_alloc_scratch(db, &scratch);
    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_TRUE(scratch != nullptr);

    c.halt = 0;
    err = hs_scan(db, data.c_str(), data.size(), 0, scratch, record_cb,
                  reinterpret_cast<void *>(&c));
    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_EQ(2U, c.matches.size());
    ASSERT_EQ(MatchRecord(3, 1003), c.matches[0]);
    ASSERT_EQ(MatchRecord(48, 105), c.matches[1]);

    hs_free_database(db);
    err = hs_free_scratch(scratch);
    ASSERT_EQ(HS_SUCCESS, err);
}

TEST(LogicalCombination, SingleComb2) {
    hs_database_t *db = nullptr;
    hs_compile_error_t *compile_err = nullptr;
    CallBackContext c;
    string data = "abbdefxxfoobarrrghabcxdefxteakettleeeeexxxxijklmxxdef";
    const char *expr[] = {"abc", "def", "foobar.*gh", "teakettle{4,10}",
                          "ijkl[mMn]", "(201 | 202 & 203) & (!204 | 205)"};
    const unsigned flags[] = {0, 0, 0, 0, 0, HS_FLAG_COMBINATION};
    const unsigned ids[] = {201, 202, 203, 204, 205, 1002};
    hs_error_t err = hs_compile_multi(expr, flags, ids, 6, HS_MODE_NOSTREAM,
                                      nullptr, &db, &compile_err);

    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_TRUE(db != nullptr);

    hs_scratch_t *scratch = nullptr;
    err = hs_alloc_scratch(db, &scratch);
    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_TRUE(scratch != nullptr);

    c.halt = 0;
    err = hs_scan(db, data.c_str(), data.size(), 0, scratch, record_cb,
                  reinterpret_cast<void *>(&c));
    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_EQ(13U, c.matches.size());
    ASSERT_EQ(MatchRecord(6, 202), c.matches[0]);
    ASSERT_EQ(MatchRecord(18, 203), c.matches[1]);
    ASSERT_EQ(MatchRecord(18, 1002), c.matches[2]);
    ASSERT_EQ(MatchRecord(21, 201), c.matches[3]);
    ASSERT_EQ(MatchRecord(21, 1002), c.matches[4]);
    ASSERT_EQ(MatchRecord(25, 202), c.matches[5]);
    ASSERT_EQ(MatchRecord(25, 1002), c.matches[6]);
    ASSERT_EQ(MatchRecord(38, 204), c.matches[7]);
    ASSERT_EQ(MatchRecord(39, 204), c.matches[8]);
    ASSERT_EQ(MatchRecord(48, 205), c.matches[9]);
    ASSERT_EQ(MatchRecord(48, 1002), c.matches[10]);
    ASSERT_EQ(MatchRecord(53, 202), c.matches[11]);
    ASSERT_EQ(MatchRecord(53, 1002), c.matches[12]);

    hs_free_database(db);
    err = hs_free_scratch(scratch);
    ASSERT_EQ(HS_SUCCESS, err);
}

TEST(LogicalCombination, SingleCombQuietSub2) {
    hs_database_t *db = nullptr;
    hs_compile_error_t *compile_err = nullptr;
    CallBackContext c;
    string data = "abbdefxxfoobarrrghabcxdefxteakettleeeeexxxxijklmxxdef";
    const char *expr[] = {"abc", "def", "foobar.*gh", "teakettle{4,10}",
                          "ijkl[mMn]", "(201 | 202 & 203) & (!204 | 205)"};
    const unsigned flags[] = {0, HS_FLAG_QUIET, HS_FLAG_QUIET, 0, HS_FLAG_QUIET,
                        HS_FLAG_COMBINATION};
    const unsigned ids[] = {201, 202, 203, 204, 205, 1002};
    hs_error_t err = hs_compile_multi(expr, flags, ids, 6, HS_MODE_NOSTREAM,
                                      nullptr, &db, &compile_err);

    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_TRUE(db != nullptr);

    hs_scratch_t *scratch = nullptr;
    err = hs_alloc_scratch(db, &scratch);
    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_TRUE(scratch != nullptr);

    c.halt = 0;
    err = hs_scan(db, data.c_str(), data.size(), 0, scratch, record_cb,
                  reinterpret_cast<void *>(&c));
    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_EQ(8U, c.matches.size());
    ASSERT_EQ(MatchRecord(18, 1002), c.matches[0]);
    ASSERT_EQ(MatchRecord(21, 201), c.matches[1]);
    ASSERT_EQ(MatchRecord(21, 1002), c.matches[2]);
    ASSERT_EQ(MatchRecord(25, 1002), c.matches[3]);
    ASSERT_EQ(MatchRecord(38, 204), c.matches[4]);
    ASSERT_EQ(MatchRecord(39, 204), c.matches[5]);
    ASSERT_EQ(MatchRecord(48, 1002), c.matches[6]);
    ASSERT_EQ(MatchRecord(53, 1002), c.matches[7]);

    hs_free_database(db);
    err = hs_free_scratch(scratch);
    ASSERT_EQ(HS_SUCCESS, err);
}

TEST(LogicalCombination, SingleComb3) {
    hs_database_t *db = nullptr;
    hs_compile_error_t *compile_err = nullptr;
    CallBackContext c;
    string data = "abcijklndefxxfoobarrrghabcxdefxteakettleeeeexxxxijklnxxdef";
    const char *expr[] = {"abc", "def", "foobar.*gh", "teakettle{4,10}",
                          "ijkl[mMn]", "((301 | 302) & 303) & (304 | 305)"};
    const unsigned flags[] = {0, 0, 0, 0, 0, HS_FLAG_COMBINATION};
    const unsigned ids[] = {301, 302, 303, 304, 305, 1003};
    hs_error_t err = hs_compile_multi(expr, flags, ids, 6, HS_MODE_NOSTREAM,
                                      nullptr, &db, &compile_err);

    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_TRUE(db != nullptr);

    hs_scratch_t *scratch = nullptr;
    err = hs_alloc_scratch(db, &scratch);
    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_TRUE(scratch != nullptr);

    c.halt = 0;
    err = hs_scan(db, data.c_str(), data.size(), 0, scratch, record_cb,
                  reinterpret_cast<void *>(&c));
    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_EQ(17U, c.matches.size());
    ASSERT_EQ(MatchRecord(3, 301), c.matches[0]);
    ASSERT_EQ(MatchRecord(8, 305), c.matches[1]);
    ASSERT_EQ(MatchRecord(11, 302), c.matches[2]);
    ASSERT_EQ(MatchRecord(23, 303), c.matches[3]);
    ASSERT_EQ(MatchRecord(23, 1003), c.matches[4]);
    ASSERT_EQ(MatchRecord(26, 301), c.matches[5]);
    ASSERT_EQ(MatchRecord(26, 1003), c.matches[6]);
    ASSERT_EQ(MatchRecord(30, 302), c.matches[7]);
    ASSERT_EQ(MatchRecord(30, 1003), c.matches[8]);
    ASSERT_EQ(MatchRecord(43, 304), c.matches[9]);
    ASSERT_EQ(MatchRecord(43, 1003), c.matches[10]);
    ASSERT_EQ(MatchRecord(44, 304), c.matches[11]);
    ASSERT_EQ(MatchRecord(44, 1003), c.matches[12]);
    ASSERT_EQ(MatchRecord(53, 305), c.matches[13]);
    ASSERT_EQ(MatchRecord(53, 1003), c.matches[14]);
    ASSERT_EQ(MatchRecord(58, 302), c.matches[15]);
    ASSERT_EQ(MatchRecord(58, 1003), c.matches[16]);

    hs_free_database(db);
    err = hs_free_scratch(scratch);
    ASSERT_EQ(HS_SUCCESS, err);
}

TEST(LogicalCombination, SingleCombQuietSub3) {
    hs_database_t *db = nullptr;
    hs_compile_error_t *compile_err = nullptr;
    CallBackContext c;
    string data = "abcijklndefxxfoobarrrghabcxdefxteakettleeeeexxxxijklnxxdef";
    const char *expr[] = {"abc", "def", "foobar.*gh", "teakettle{4,10}",
                          "ijkl[mMn]", "((301 | 302) & 303) & (304 | 305)"};
    const unsigned flags[] = {HS_FLAG_QUIET, HS_FLAG_QUIET, 0, HS_FLAG_QUIET,
                        HS_FLAG_QUIET, HS_FLAG_COMBINATION};
    const unsigned ids[] = {301, 302, 303, 304, 305, 1003};
    hs_error_t err = hs_compile_multi(expr, flags, ids, 6, HS_MODE_NOSTREAM,
                                      nullptr, &db, &compile_err);

    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_TRUE(db != nullptr);

    hs_scratch_t *scratch = nullptr;
    err = hs_alloc_scratch(db, &scratch);
    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_TRUE(scratch != nullptr);

    c.halt = 0;
    err = hs_scan(db, data.c_str(), data.size(), 0, scratch, record_cb,
                  reinterpret_cast<void *>(&c));
    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_EQ(8U, c.matches.size());
    ASSERT_EQ(MatchRecord(23, 303), c.matches[0]);
    ASSERT_EQ(MatchRecord(23, 1003), c.matches[1]);
    ASSERT_EQ(MatchRecord(26, 1003), c.matches[2]);
    ASSERT_EQ(MatchRecord(30, 1003), c.matches[3]);
    ASSERT_EQ(MatchRecord(43, 1003), c.matches[4]);
    ASSERT_EQ(MatchRecord(44, 1003), c.matches[5]);
    ASSERT_EQ(MatchRecord(53, 1003), c.matches[6]);
    ASSERT_EQ(MatchRecord(58, 1003), c.matches[7]);

    hs_free_database(db);
    err = hs_free_scratch(scratch);
    ASSERT_EQ(HS_SUCCESS, err);
}

TEST(LogicalCombination, MultiCombDupSub4) {
    hs_database_t *db = nullptr;
    hs_compile_error_t *compile_err = nullptr;
    CallBackContext c;
    string data = "abbdefxxfoobarrrghabcxdefxteakettleeeeexxxxijklmxxdef";
    const char *expr[] = {"abc", "def", "foobar.*gh", "teakettle{4,10}",
                          "ijkl[mMn]", "(201 & 202 & 203) | (204 & !205)",
                          "(201 | 202 & 203) & (!204 | 205)",
                          "((201 | 202) & 203) & (204 | 205)"};
    const unsigned flags[] = {0, 0, 0, 0, 0, HS_FLAG_COMBINATION,
                        HS_FLAG_COMBINATION, HS_FLAG_COMBINATION};
    const unsigned ids[] = {201, 202, 203, 204, 205, 1001, 1002, 1003};
    hs_error_t err = hs_compile_multi(expr, flags, ids, 8, HS_MODE_NOSTREAM,
                                      nullptr, &db, &compile_err);

    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_TRUE(db != nullptr);

    hs_scratch_t *scratch = nullptr;
    err = hs_alloc_scratch(db, &scratch);
    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_TRUE(scratch != nullptr);

    c.halt = 0;
    err = hs_scan(db, data.c_str(), data.size(), 0, scratch, record_cb,
                  reinterpret_cast<void *>(&c));
    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_EQ(23U, c.matches.size());
    ASSERT_EQ(MatchRecord(6, 202), c.matches[0]);
    ASSERT_EQ(MatchRecord(18, 203), c.matches[1]);
    ASSERT_EQ(MatchRecord(18, 1002), c.matches[2]);
    ASSERT_EQ(MatchRecord(21, 201), c.matches[3]);
    ASSERT_EQ(MatchRecord(21, 1001), c.matches[4]);
    ASSERT_EQ(MatchRecord(21, 1002), c.matches[5]);
    ASSERT_EQ(MatchRecord(25, 202), c.matches[6]);
    ASSERT_EQ(MatchRecord(25, 1001), c.matches[7]);
    ASSERT_EQ(MatchRecord(25, 1002), c.matches[8]);
    ASSERT_EQ(MatchRecord(38, 204), c.matches[9]);
    ASSERT_EQ(MatchRecord(38, 1001), c.matches[10]);
    ASSERT_EQ(MatchRecord(38, 1003), c.matches[11]);
    ASSERT_EQ(MatchRecord(39, 204), c.matches[12]);
    ASSERT_EQ(MatchRecord(39, 1001), c.matches[13]);
    ASSERT_EQ(MatchRecord(39, 1003), c.matches[14]);
    ASSERT_EQ(MatchRecord(48, 205), c.matches[15]);
    ASSERT_EQ(MatchRecord(48, 1001), c.matches[16]);
    ASSERT_EQ(MatchRecord(48, 1002), c.matches[17]);
    ASSERT_EQ(MatchRecord(48, 1003), c.matches[18]);
    ASSERT_EQ(MatchRecord(53, 202), c.matches[19]);
    ASSERT_EQ(MatchRecord(53, 1001), c.matches[20]);
    ASSERT_EQ(MatchRecord(53, 1002), c.matches[21]);
    ASSERT_EQ(MatchRecord(53, 1003), c.matches[22]);

    hs_free_database(db);
    err = hs_free_scratch(scratch);
    ASSERT_EQ(HS_SUCCESS, err);
}

TEST(LogicalCombination, MultiCombQuietDupSub4) {
    hs_database_t *db = nullptr;
    hs_compile_error_t *compile_err = nullptr;
    CallBackContext c;
    string data = "abbdefxxfoobarrrghabcxdefxteakettleeeeexxxxijklmxxdef";
    const char *expr[] = {"abc", "def", "foobar.*gh", "teakettle{4,10}",
                          "ijkl[mMn]", "(201 & 202 & 203) | (204 & !205)",
                          "(201 | 202 & 203) & (!204 | 205)",
                          "((201 | 202) & 203) & (204 | 205)"};
    const unsigned flags[] = {HS_FLAG_QUIET, HS_FLAG_QUIET, HS_FLAG_QUIET, 0,
                        HS_FLAG_QUIET, HS_FLAG_COMBINATION,
                        HS_FLAG_COMBINATION, HS_FLAG_COMBINATION};
    const unsigned ids[] = {201, 202, 203, 204, 205, 1001, 1002, 1003};
    hs_error_t err = hs_compile_multi(expr, flags, ids, 8, HS_MODE_NOSTREAM,
                                      nullptr, &db, &compile_err);

    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_TRUE(db != nullptr);

    hs_scratch_t *scratch = nullptr;
    err = hs_alloc_scratch(db, &scratch);
    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_TRUE(scratch != nullptr);

    c.halt = 0;
    err = hs_scan(db, data.c_str(), data.size(), 0, scratch, record_cb,
                  reinterpret_cast<void *>(&c));
    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_EQ(17U, c.matches.size());
    ASSERT_EQ(MatchRecord(18, 1002), c.matches[0]);
    ASSERT_EQ(MatchRecord(21, 1001), c.matches[1]);
    ASSERT_EQ(MatchRecord(21, 1002), c.matches[2]);
    ASSERT_EQ(MatchRecord(25, 1001), c.matches[3]);
    ASSERT_EQ(MatchRecord(25, 1002), c.matches[4]);
    ASSERT_EQ(MatchRecord(38, 204), c.matches[5]);
    ASSERT_EQ(MatchRecord(38, 1001), c.matches[6]);
    ASSERT_EQ(MatchRecord(38, 1003), c.matches[7]);
    ASSERT_EQ(MatchRecord(39, 204), c.matches[8]);
    ASSERT_EQ(MatchRecord(39, 1001), c.matches[9]);
    ASSERT_EQ(MatchRecord(39, 1003), c.matches[10]);
    ASSERT_EQ(MatchRecord(48, 1001), c.matches[11]);
    ASSERT_EQ(MatchRecord(48, 1002), c.matches[12]);
    ASSERT_EQ(MatchRecord(48, 1003), c.matches[13]);
    ASSERT_EQ(MatchRecord(53, 1001), c.matches[14]);
    ASSERT_EQ(MatchRecord(53, 1002), c.matches[15]);
    ASSERT_EQ(MatchRecord(53, 1003), c.matches[16]);

    hs_free_database(db);
    err = hs_free_scratch(scratch);
    ASSERT_EQ(HS_SUCCESS, err);
}

TEST(LogicalCombination, MultiCombUniSub5) {
    hs_database_t *db = nullptr;
    hs_compile_error_t *compile_err = nullptr;
    CallBackContext c;
    string data = "abcdefxxfoobarrrghabcxdefxteakettleeeeexxxxijklmxxdef"
                  "-----------------------------------------------"
                  "cbbfedxxgoogleeecncbaxfedxhaystacksssssxxxxijkloxxfed"
                  "-----------------------------------------------"
                  "cabijklRfeexxgoobarrrjpcabxfeexshockwaveeeeexxxxijklsxxfee"
                  "------------------------------------------";
    const char *expr[] = {"abc", "def", "foobar.*gh", "teakettle{4,10}",
                          "ijkl[mMn]", "cba", "fed", "google.*cn",
                          "haystacks{4,8}", "ijkl[oOp]", "cab", "fee",
                          "goobar.*jp", "shockwave{4,6}", "ijkl[rRs]",
                          "(101 & 102 & 103) | (104 & !105)",
                          "(201 | 202 & 203) & (!204 | 205)",
                          "((301 | 302) & 303) & (304 | 305)"};
    const unsigned flags[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                        HS_FLAG_COMBINATION, HS_FLAG_COMBINATION,
                        HS_FLAG_COMBINATION};
    const unsigned ids[] = {101, 102, 103, 104, 105, 201, 202, 203, 204, 205, 301,
                      302, 303, 304, 305, 1001, 1002, 1003};
    hs_error_t err = hs_compile_multi(expr, flags, ids, 18, HS_MODE_NOSTREAM,
                                      nullptr, &db, &compile_err);

    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_TRUE(db != nullptr);

    hs_scratch_t *scratch = nullptr;
    err = hs_alloc_scratch(db, &scratch);
    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_TRUE(scratch != nullptr);

    c.halt = 0;
    err = hs_scan(db, data.c_str(), data.size(), 0, scratch, record_cb,
                  reinterpret_cast<void *>(&c));
    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_EQ(46U, c.matches.size());
    ASSERT_EQ(MatchRecord(3, 101), c.matches[0]);
    ASSERT_EQ(MatchRecord(6, 102), c.matches[1]);
    ASSERT_EQ(MatchRecord(18, 103), c.matches[2]);
    ASSERT_EQ(MatchRecord(18, 1001), c.matches[3]);
    ASSERT_EQ(MatchRecord(21, 101), c.matches[4]);
    ASSERT_EQ(MatchRecord(21, 1001), c.matches[5]);
    ASSERT_EQ(MatchRecord(25, 102), c.matches[6]);
    ASSERT_EQ(MatchRecord(25, 1001), c.matches[7]);
    ASSERT_EQ(MatchRecord(38, 104), c.matches[8]);
    ASSERT_EQ(MatchRecord(38, 1001), c.matches[9]);
    ASSERT_EQ(MatchRecord(39, 104), c.matches[10]);
    ASSERT_EQ(MatchRecord(39, 1001), c.matches[11]);
    ASSERT_EQ(MatchRecord(48, 105), c.matches[12]);
    ASSERT_EQ(MatchRecord(48, 1001), c.matches[13]);
    ASSERT_EQ(MatchRecord(53, 102), c.matches[14]);
    ASSERT_EQ(MatchRecord(53, 1001), c.matches[15]);
    ASSERT_EQ(MatchRecord(106, 202), c.matches[16]);
    ASSERT_EQ(MatchRecord(118, 203), c.matches[17]);
    ASSERT_EQ(MatchRecord(118, 1002), c.matches[18]);
    ASSERT_EQ(MatchRecord(121, 201), c.matches[19]);
    ASSERT_EQ(MatchRecord(121, 1002), c.matches[20]);
    ASSERT_EQ(MatchRecord(125, 202), c.matches[21]);
    ASSERT_EQ(MatchRecord(125, 1002), c.matches[22]);
    ASSERT_EQ(MatchRecord(138, 204), c.matches[23]);
    ASSERT_EQ(MatchRecord(139, 204), c.matches[24]);
    ASSERT_EQ(MatchRecord(148, 205), c.matches[25]);
    ASSERT_EQ(MatchRecord(148, 1002), c.matches[26]);
    ASSERT_EQ(MatchRecord(153, 202), c.matches[27]);
    ASSERT_EQ(MatchRecord(153, 1002), c.matches[28]);
    ASSERT_EQ(MatchRecord(203, 301), c.matches[29]);
    ASSERT_EQ(MatchRecord(208, 305), c.matches[30]);
    ASSERT_EQ(MatchRecord(211, 302), c.matches[31]);
    ASSERT_EQ(MatchRecord(223, 303), c.matches[32]);
    ASSERT_EQ(MatchRecord(223, 1003), c.matches[33]);
    ASSERT_EQ(MatchRecord(226, 301), c.matches[34]);
    ASSERT_EQ(MatchRecord(226, 1003), c.matches[35]);
    ASSERT_EQ(MatchRecord(230, 302), c.matches[36]);
    ASSERT_EQ(MatchRecord(230, 1003), c.matches[37]);
    ASSERT_EQ(MatchRecord(243, 304), c.matches[38]);
    ASSERT_EQ(MatchRecord(243, 1003), c.matches[39]);
    ASSERT_EQ(MatchRecord(244, 304), c.matches[40]);
    ASSERT_EQ(MatchRecord(244, 1003), c.matches[41]);
    ASSERT_EQ(MatchRecord(253, 305), c.matches[42]);
    ASSERT_EQ(MatchRecord(253, 1003), c.matches[43]);
    ASSERT_EQ(MatchRecord(258, 302), c.matches[44]);
    ASSERT_EQ(MatchRecord(258, 1003), c.matches[45]);

    hs_free_database(db);
    err = hs_free_scratch(scratch);
    ASSERT_EQ(HS_SUCCESS, err);
}

TEST(LogicalCombination, MultiCombQuietUniSub5) {
    hs_database_t *db = nullptr;
    hs_compile_error_t *compile_err = nullptr;
    CallBackContext c;
    string data = "abcdefxxfoobarrrghabcxdefxteakettleeeeexxxxijklmxxdef"
                  "-----------------------------------------------"
                  "cbbfedxxgoogleeecncbaxfedxhaystacksssssxxxxijkloxxfed"
                  "-----------------------------------------------"
                  "cabijklRfeexxgoobarrrjpcabxfeexshockwaveeeeexxxxijklsxxfee"
                  "------------------------------------------";
    const char *expr[] = {"abc", "def", "foobar.*gh", "teakettle{4,10}",
                          "ijkl[mMn]", "cba", "fed", "google.*cn",
                          "haystacks{4,8}", "ijkl[oOp]", "cab", "fee",
                          "goobar.*jp", "shockwave{4,6}", "ijkl[rRs]",
                          "(101 & 102 & 103) | (104 & !105)",
                          "(201 | 202 & 203) & (!204 | 205)",
                          "((301 | 302) & 303) & (304 | 305)"};
    const unsigned flags[] = {0, HS_FLAG_QUIET, HS_FLAG_QUIET, HS_FLAG_QUIET, 0,
                        HS_FLAG_QUIET, 0, HS_FLAG_QUIET, 0, HS_FLAG_QUIET,
                        HS_FLAG_QUIET, HS_FLAG_QUIET, 0, HS_FLAG_QUIET, 0,
                        HS_FLAG_COMBINATION, HS_FLAG_COMBINATION,
                        HS_FLAG_COMBINATION};
    const unsigned ids[] = {101, 102, 103, 104, 105, 201, 202, 203, 204, 205, 301,
                      302, 303, 304, 305, 1001, 1002, 1003};
    hs_error_t err = hs_compile_multi(expr, flags, ids, 18, HS_MODE_NOSTREAM,
                                      nullptr, &db, &compile_err);

    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_TRUE(db != nullptr);

    hs_scratch_t *scratch = nullptr;
    err = hs_alloc_scratch(db, &scratch);
    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_TRUE(scratch != nullptr);

    c.halt = 0;
    err = hs_scan(db, data.c_str(), data.size(), 0, scratch, record_cb,
                  reinterpret_cast<void *>(&c));
    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_EQ(30U, c.matches.size());
    ASSERT_EQ(MatchRecord(3, 101), c.matches[0]);
    ASSERT_EQ(MatchRecord(18, 1001), c.matches[1]);
    ASSERT_EQ(MatchRecord(21, 101), c.matches[2]);
    ASSERT_EQ(MatchRecord(21, 1001), c.matches[3]);
    ASSERT_EQ(MatchRecord(25, 1001), c.matches[4]);
    ASSERT_EQ(MatchRecord(38, 1001), c.matches[5]);
    ASSERT_EQ(MatchRecord(39, 1001), c.matches[6]);
    ASSERT_EQ(MatchRecord(48, 105), c.matches[7]);
    ASSERT_EQ(MatchRecord(48, 1001), c.matches[8]);
    ASSERT_EQ(MatchRecord(53, 1001), c.matches[9]);
    ASSERT_EQ(MatchRecord(106, 202), c.matches[10]);
    ASSERT_EQ(MatchRecord(118, 1002), c.matches[11]);
    ASSERT_EQ(MatchRecord(121, 1002), c.matches[12]);
    ASSERT_EQ(MatchRecord(125, 202), c.matches[13]);
    ASSERT_EQ(MatchRecord(125, 1002), c.matches[14]);
    ASSERT_EQ(MatchRecord(138, 204), c.matches[15]);
    ASSERT_EQ(MatchRecord(139, 204), c.matches[16]);
    ASSERT_EQ(MatchRecord(148, 1002), c.matches[17]);
    ASSERT_EQ(MatchRecord(153, 202), c.matches[18]);
    ASSERT_EQ(MatchRecord(153, 1002), c.matches[19]);
    ASSERT_EQ(MatchRecord(208, 305), c.matches[20]);
    ASSERT_EQ(MatchRecord(223, 303), c.matches[21]);
    ASSERT_EQ(MatchRecord(223, 1003), c.matches[22]);
    ASSERT_EQ(MatchRecord(226, 1003), c.matches[23]);
    ASSERT_EQ(MatchRecord(230, 1003), c.matches[24]);
    ASSERT_EQ(MatchRecord(243, 1003), c.matches[25]);
    ASSERT_EQ(MatchRecord(244, 1003), c.matches[26]);
    ASSERT_EQ(MatchRecord(253, 305), c.matches[27]);
    ASSERT_EQ(MatchRecord(253, 1003), c.matches[28]);
    ASSERT_EQ(MatchRecord(258, 1003), c.matches[29]);

    hs_free_database(db);
    err = hs_free_scratch(scratch);
    ASSERT_EQ(HS_SUCCESS, err);
}

TEST(LogicalCombination, SingleCombPurelyNegative6) {
    hs_database_t *db = nullptr;
    hs_compile_error_t *compile_err = nullptr;
    CallBackContext c;
    string data = "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx";
    const char *expr[] = {"abc", "def", "foobar.*gh", "teakettle{4,10}",
                          "ijkl[mMn]", "(!201 | 202 & 203) & (!204 | 205)"};
    const unsigned flags[] = {0, 0, 0, 0, 0, HS_FLAG_COMBINATION};
    const unsigned ids[] = {201, 202, 203, 204, 205, 1002};
    hs_error_t err = hs_compile_multi(expr, flags, ids, 6, HS_MODE_NOSTREAM,
                                      nullptr, &db, &compile_err);

    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_TRUE(db != nullptr);

    hs_scratch_t *scratch = nullptr;
    err = hs_alloc_scratch(db, &scratch);
    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_TRUE(scratch != nullptr);

    c.halt = 0;
    err = hs_scan(db, data.c_str(), data.size(), 0, scratch, record_cb,
                  reinterpret_cast<void *>(&c));
    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_EQ(1U, c.matches.size());
    ASSERT_EQ(MatchRecord(53, 1002), c.matches[0]);

    hs_free_database(db);
    err = hs_free_scratch(scratch);
    ASSERT_EQ(HS_SUCCESS, err);
}

TEST(LogicalCombination, SingleCombQuietPurelyNegative6) {
    hs_database_t *db = nullptr;
    hs_compile_error_t *compile_err = nullptr;
    CallBackContext c;
    string data = "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx";
    const char *expr[] = {"abc", "def", "foobar.*gh", "teakettle{4,10}",
                          "ijkl[mMn]", "(!201 | 202 & 203) & (!204 | 205)"};
    const unsigned flags[] = {0, 0, 0, 0, 0, HS_FLAG_COMBINATION | HS_FLAG_QUIET};
    const unsigned ids[] = {201, 202, 203, 204, 205, 1002};
    hs_error_t err = hs_compile_multi(expr, flags, ids, 6, HS_MODE_NOSTREAM,
                                      nullptr, &db, &compile_err);

    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_TRUE(db != nullptr);

    hs_scratch_t *scratch = nullptr;
    err = hs_alloc_scratch(db, &scratch);
    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_TRUE(scratch != nullptr);

    c.halt = 0;
    err = hs_scan(db, data.c_str(), data.size(), 0, scratch, record_cb,
                  reinterpret_cast<void *>(&c));
    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_EQ(0U, c.matches.size());

    hs_free_database(db);
    err = hs_free_scratch(scratch);
    ASSERT_EQ(HS_SUCCESS, err);
}

TEST(LogicalCombination, MultiCombPurelyNegativeUniSub6) {
    hs_database_t *db = nullptr;
    hs_compile_error_t *compile_err = nullptr;
    CallBackContext c;
    string data = "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
                  "-----------------------------------------------"
                  "xxxfedxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
                  "-----------------------------------------------"
                  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
                  "------------------------------------------";
    const char *expr[] = {"abc", "def", "foobar.*gh", "teakettle{4,10}",
                          "ijkl[mMn]", "cba", "fed", "google.*cn",
                          "haystacks{4,8}", "ijkl[oOp]", "cab", "fee",
                          "goobar.*jp", "shockwave{4,6}", "ijkl[rRs]",
                          "(101 & 102 & 103) | (!104 & !105)",
                          "(!201 | 202 & 203) & (!204 | 205)",
                          "((301 | 302) & 303) & (304 | 305)"};
    const unsigned flags[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                        HS_FLAG_COMBINATION, HS_FLAG_COMBINATION,
                        HS_FLAG_COMBINATION};
    const unsigned ids[] = {101, 102, 103, 104, 105, 201, 202, 203, 204, 205, 301,
                      302, 303, 304, 305, 1001, 1002, 1003};
    hs_error_t err = hs_compile_multi(expr, flags, ids, 18, HS_MODE_NOSTREAM,
                                      nullptr, &db, &compile_err);

    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_TRUE(db != nullptr);

    hs_scratch_t *scratch = nullptr;
    err = hs_alloc_scratch(db, &scratch);
    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_TRUE(scratch != nullptr);

    c.halt = 0;
    err = hs_scan(db, data.c_str(), data.size(), 0, scratch, record_cb,
                  reinterpret_cast<void *>(&c));
    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_EQ(3U, c.matches.size());
    ASSERT_EQ(MatchRecord(106, 202), c.matches[0]);
    ASSERT_EQ(MatchRecord(106, 1002), c.matches[1]);
    ASSERT_EQ(MatchRecord(300, 1001), c.matches[2]);

    hs_free_database(db);
    err = hs_free_scratch(scratch);
    ASSERT_EQ(HS_SUCCESS, err);
}

TEST(LogicalCombination, MultiCombPurelyNegativeUniSubEOD6) {
    hs_database_t *db = nullptr;
    hs_compile_error_t *compile_err = nullptr;
    CallBackContext c;
    string data = "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
                  "-----------------------------------------------"
                  "xdefedxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
                  "-----------------------------------------------"
                  "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx"
                  "-------------------------------------defed";
    const char *expr[] = {"abc", "defed", "foobar.*gh", "teakettle{4,10}",
                          "ijkl[mMn]", "cba", "fed", "google.*cn",
                          "haystacks{4,8}", "ijkl[oOp]", "cab", "fee",
                          "goobar.*jp", "shockwave{4,6}", "ijkl[rRs]",
                          "(101 & 102 & 103) | (!104 & !105)",
                          "(!201 | 202 & 203) & (!204 | 205)",
                          "((301 | 302) & 303) & (304 | 305)"};
    const unsigned flags[] = {0, 0, 0, 0, 0, 0, HS_FLAG_MULTILINE,
                        0, 0, 0, 0, 0, 0, 0, 0,
                        HS_FLAG_COMBINATION, HS_FLAG_COMBINATION,
                        HS_FLAG_COMBINATION};
    const unsigned ids[] = {101, 102, 103, 104, 105, 201, 202, 203, 204, 205, 301,
                      302, 303, 304, 305, 1001, 1002, 1003};
    hs_error_t err = hs_compile_multi(expr, flags, ids, 18, HS_MODE_NOSTREAM,
                                      nullptr, &db, &compile_err);

    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_TRUE(db != nullptr);

    hs_scratch_t *scratch = nullptr;
    err = hs_alloc_scratch(db, &scratch);
    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_TRUE(scratch != nullptr);

    c.halt = 0;
    err = hs_scan(db, data.c_str(), data.size(), 0, scratch, record_cb,
                  reinterpret_cast<void *>(&c));
    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_EQ(8U, c.matches.size());
    ASSERT_EQ(MatchRecord(106, 102), c.matches[0]);
    ASSERT_EQ(MatchRecord(106, 202), c.matches[1]);
    ASSERT_EQ(MatchRecord(106, 1001), c.matches[2]);
    ASSERT_EQ(MatchRecord(106, 1002), c.matches[3]);
    ASSERT_EQ(MatchRecord(300, 102), c.matches[4]);
    ASSERT_EQ(MatchRecord(300, 202), c.matches[5]);
    ASSERT_EQ(MatchRecord(300, 1001), c.matches[6]);
    ASSERT_EQ(MatchRecord(300, 1002), c.matches[7]);

    hs_free_database(db);
    err = hs_free_scratch(scratch);
    ASSERT_EQ(HS_SUCCESS, err);
}

TEST(LogicalCombination, MultiCombStream1) {
    hs_database_t *db = nullptr;
    hs_compile_error_t *compile_err = nullptr;
    CallBackContext c;
    string data[] = {"xxxxxxxabcxxxxxxxdefxxxghixxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                     "xxxxxxxxxxxxxxxxghixxxxxxxxxxxabcxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                     "xxxxxxxxxxxxxxxxdefxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                     "xxxxxxxxxxxxxxxxxyzxxxxxxxxxxxxxxxxxxxxxghixxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                     "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                     "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                     "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                     "xxxxxghixxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                     "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx",
                     "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxzxy",
                     "z"};
    const char *expr[] = {"abc", "def", "xyz", "zxyz",
                          "101 & 102", "201 & !202"};
    const unsigned flags[] = {0, 0, 0, 0, HS_FLAG_COMBINATION, HS_FLAG_COMBINATION};
    const unsigned ids[] = {101, 102, 201, 202, 1001, 1002};
    hs_error_t err = hs_compile_multi(expr, flags, ids, 6, HS_MODE_STREAM,
                                      nullptr, &db, &compile_err);

    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_TRUE(db != nullptr);

    hs_scratch_t *scratch = nullptr;
    err = hs_alloc_scratch(db, &scratch);
    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_TRUE(scratch != nullptr);

    hs_stream_t *stream = nullptr;
    err = hs_open_stream(db, 0, &stream);
    ASSERT_EQ(HS_SUCCESS, err);
    ASSERT_TRUE(stream != nullptr);

    c.halt = 0;
    int i;
    for (i = 0; i < 11; i++) {
        err = hs_scan_stream(stream, data[i].c_str(), data[i].size(), 0,
                             scratch, record_cb, reinterpret_cast<void *>(&c));
        ASSERT_EQ(HS_SUCCESS, err);
    }
    err = hs_close_stream(stream, scratch, dummy_cb, nullptr);
    ASSERT_EQ(HS_SUCCESS, err);

    ASSERT_EQ(11U, c.matches.size());
    ASSERT_EQ(MatchRecord(10, 101), c.matches[0]);
    ASSERT_EQ(MatchRecord(20, 102), c.matches[1]);
    ASSERT_EQ(MatchRecord(20, 1001), c.matches[2]);
    ASSERT_EQ(MatchRecord(109, 101), c.matches[3]);
    ASSERT_EQ(MatchRecord(109, 1001), c.matches[4]);
    ASSERT_EQ(MatchRecord(171, 102), c.matches[5]);
    ASSERT_EQ(MatchRecord(171, 1001), c.matches[6]);
    ASSERT_EQ(MatchRecord(247, 201), c.matches[7]);
    ASSERT_EQ(MatchRecord(247, 1002), c.matches[8]);
    ASSERT_EQ(MatchRecord(761, 201), c.matches[9]);
    ASSERT_EQ(MatchRecord(761, 202), c.matches[10]);

    hs_free_database(db);
    err = hs_free_scratch(scratch);
    ASSERT_EQ(HS_SUCCESS, err);
}

namespace {

void runCombTestAllModes(const vector<pattern> &pats, const string &data,
                         const vector<MatchRecord> &expected,
                         const vector<size_t> &stream_chunks = {0, 1, 2}) {
    // 1. Block mode
    {
        hs_database_t *db = buildDB(pats, HS_MODE_BLOCK);
        ASSERT_NE(nullptr, db);
        hs_scratch_t *scratch = nullptr;
        ASSERT_EQ(HS_SUCCESS, hs_alloc_scratch(db, &scratch));

        CallBackContext c;
        hs_error_t err = hs_scan(db, data.c_str(), data.size(), 0, scratch,
                                 record_cb, &c);
        EXPECT_EQ(HS_SUCCESS, err);
        EXPECT_EQ(expected, c.matches);

        ASSERT_EQ(HS_SUCCESS, hs_free_scratch(scratch));
        hs_free_database(db);
    }

    // 2. Streaming mode (various chunk sizes; 0 = single write)
    {
        hs_database_t *db = buildDB(pats, HS_MODE_STREAM);
        ASSERT_NE(nullptr, db);
        hs_scratch_t *scratch = nullptr;
        ASSERT_EQ(HS_SUCCESS, hs_alloc_scratch(db, &scratch));

        for (size_t chunk : stream_chunks) {
            hs_stream_t *stream = nullptr;
            ASSERT_EQ(HS_SUCCESS, hs_open_stream(db, 0, &stream));
            CallBackContext c;
            if (chunk == 0) {
                if (!data.empty()) {
                    EXPECT_EQ(HS_SUCCESS,
                              hs_scan_stream(stream, data.c_str(), data.size(),
                                             0, scratch, record_cb, &c));
                }
            } else {
                for (size_t off = 0; off < data.size(); off += chunk) {
                    size_t n = min(chunk, data.size() - off);
                    EXPECT_EQ(HS_SUCCESS,
                              hs_scan_stream(stream, data.c_str() + off, n, 0,
                                             scratch, record_cb, &c));
                }
            }
            EXPECT_EQ(HS_SUCCESS, hs_close_stream(stream, scratch, record_cb, &c));
            EXPECT_EQ(expected, c.matches) << "chunk=" << chunk;
        }

        ASSERT_EQ(HS_SUCCESS, hs_free_scratch(scratch));
        hs_free_database(db);
    }

    // 3. Vectored mode
    {
        hs_database_t *db = buildDB(pats, HS_MODE_VECTORED);
        ASSERT_NE(nullptr, db);
        hs_scratch_t *scratch = nullptr;
        ASSERT_EQ(HS_SUCCESS, hs_alloc_scratch(db, &scratch));

        CallBackContext c;
        if (data.empty()) {
            const char *ptrs[1] = {""};
            const unsigned lens[1] = {0};
            EXPECT_EQ(HS_SUCCESS,
                      hs_scan_vector(db, ptrs, lens, 1, 0, scratch, record_cb, &c));
        } else {
            size_t half = data.size() / 2;
            const char *ptrs[2] = {data.c_str(), data.c_str() + half};
            const unsigned lens[2] = {(unsigned)half,
                                      (unsigned)(data.size() - half)};
            EXPECT_EQ(HS_SUCCESS,
                      hs_scan_vector(db, ptrs, lens, 2, 0, scratch, record_cb, &c));
        }
        EXPECT_EQ(expected, c.matches);

        ASSERT_EQ(HS_SUCCESS, hs_free_scratch(scratch));
        hs_free_database(db);
    }
}

struct HaltOnIdContext {
    unsigned halt_id = 0;
    vector<MatchRecord> matches;
};

int halt_on_id_cb(unsigned id, unsigned long long, unsigned long long to,
                  unsigned, void *ctx) {
    auto *c = static_cast<HaltOnIdContext *>(ctx);
    c->matches.emplace_back(to, id);
    return id == c->halt_id ? 1 : 0;
}

} // namespace

TEST(LogicalCombination, SingleMatchOperands) {
    const vector<MatchRecord> expected = {
        MatchRecord(2, 1), MatchRecord(4, 2), MatchRecord(4, 0)
    };

    // Baseline: /(1 & 2)/HC, /01/H, /23/H
    {
        vector<pattern> pats = {
            pattern("1 & 2", HS_FLAG_COMBINATION | HS_FLAG_SINGLEMATCH, 0),
            pattern("01", HS_FLAG_SINGLEMATCH, 1),
            pattern("23", HS_FLAG_SINGLEMATCH, 2),
        };
        runCombTestAllModes(pats, "0123", expected);
        runCombTestAllModes(pats, "01234567", expected);
    }

    // Issue #357 Case 1: /(1 & 2)/C, /01/H, /23/H
    {
        vector<pattern> pats = {
            pattern("1 & 2", HS_FLAG_COMBINATION, 0),
            pattern("01", HS_FLAG_SINGLEMATCH, 1),
            pattern("23", HS_FLAG_SINGLEMATCH, 2),
        };
        runCombTestAllModes(pats, "0123", expected);
        runCombTestAllModes(pats, "01234567", expected);
    }
}

TEST(LogicalCombination, SingleMatchAndMaxOffsetOperands) {
    hs_expr_ext max2{};
    max2.flags = HS_EXT_FLAG_MAX_OFFSET;
    max2.max_offset = 2;

    hs_expr_ext max4{};
    max4.flags = HS_EXT_FLAG_MAX_OFFSET;
    max4.max_offset = 4;

    const vector<MatchRecord> expected = {
        MatchRecord(2, 1), MatchRecord(4, 2), MatchRecord(4, 0)
    };

    // Issue #357 Case 2: /(1 & 2)/HC, /01/H{max_offset=2}, /23/H
    {
        vector<pattern> pats = {
            pattern("1 & 2", HS_FLAG_COMBINATION | HS_FLAG_SINGLEMATCH, 0),
            pattern("01", HS_FLAG_SINGLEMATCH, 1, max2),
            pattern("23", HS_FLAG_SINGLEMATCH, 2),
        };
        runCombTestAllModes(pats, "0123", expected);
        runCombTestAllModes(pats, "01234567", expected);
        // When operand 1 misses max_offset=2, only operand 2 matches.
        runCombTestAllModes(pats, "x0123", {MatchRecord(5, 2)});
    }

    // Issue #357 Case 3: /(1 & 2)/C, /01/H{max_offset=2}, /23/H
    {
        vector<pattern> pats = {
            pattern("1 & 2", HS_FLAG_COMBINATION, 0),
            pattern("01", HS_FLAG_SINGLEMATCH, 1, max2),
            pattern("23", HS_FLAG_SINGLEMATCH, 2),
        };
        runCombTestAllModes(pats, "0123", expected);
        runCombTestAllModes(pats, "01234567", expected);
        runCombTestAllModes(pats, "x0123", {MatchRecord(5, 2)});
    }

    // Both operands with max_offset and HS_FLAG_SINGLEMATCH
    {
        vector<pattern> pats = {
            pattern("1 & 2", HS_FLAG_COMBINATION, 0),
            pattern("01", HS_FLAG_SINGLEMATCH, 1, max2),
            pattern("23", HS_FLAG_SINGLEMATCH, 2, max4),
        };
        runCombTestAllModes(pats, "0123", expected);
        runCombTestAllModes(pats, "01234567", expected);
    }

    // Second operand with max_offset=4, first floating
    {
        vector<pattern> pats = {
            pattern("1 & 2", HS_FLAG_COMBINATION | HS_FLAG_SINGLEMATCH, 0),
            pattern("01", HS_FLAG_SINGLEMATCH, 1),
            pattern("23", HS_FLAG_SINGLEMATCH, 2, max4),
        };
        runCombTestAllModes(pats, "0123", expected);
        runCombTestAllModes(pats, "01234567", expected);
    }
}

TEST(LogicalCombination, QuietSingleMatchOperands) {
    hs_expr_ext max2{};
    max2.flags = HS_EXT_FLAG_MAX_OFFSET;
    max2.max_offset = 2;

    const vector<MatchRecord> expected = {MatchRecord(4, 0)};

    for (unsigned cflag :
         {HS_FLAG_COMBINATION, HS_FLAG_COMBINATION | HS_FLAG_SINGLEMATCH}) {
        vector<pattern> pats1 = {
            pattern("1 & 2", cflag, 0),
            pattern("01", HS_FLAG_SINGLEMATCH | HS_FLAG_QUIET, 1),
            pattern("23", HS_FLAG_SINGLEMATCH | HS_FLAG_QUIET, 2),
        };
        runCombTestAllModes(pats1, "0123", expected);

        vector<pattern> pats2 = {
            pattern("1 & 2", cflag, 0),
            pattern("01", HS_FLAG_SINGLEMATCH | HS_FLAG_QUIET, 1, max2),
            pattern("23", HS_FLAG_SINGLEMATCH | HS_FLAG_QUIET, 2),
        };
        runCombTestAllModes(pats2, "0123", expected);
        runCombTestAllModes(pats2, "01234567", expected);
    }
}

TEST(LogicalCombination, SameOffsetSingleMatchOperands) {
    hs_expr_ext max2{};
    max2.flags = HS_EXT_FLAG_MAX_OFFSET;
    max2.max_offset = 2;

    for (unsigned cflag :
         {HS_FLAG_COMBINATION, HS_FLAG_COMBINATION | HS_FLAG_SINGLEMATCH}) {
        vector<pattern> pats = {
            pattern("1 & 2", cflag, 0),
            pattern("01", HS_FLAG_SINGLEMATCH, 1, max2),
            pattern("1", HS_FLAG_SINGLEMATCH, 2),
        };
        for (unsigned mode : {HS_MODE_BLOCK, HS_MODE_STREAM, HS_MODE_VECTORED}) {
            hs_database_t *db = buildDB(pats, mode);
            ASSERT_NE(nullptr, db);
            hs_scratch_t *scratch = nullptr;
            ASSERT_EQ(HS_SUCCESS, hs_alloc_scratch(db, &scratch));

            for (const string &data : {string("01"), string("0123")}) {
                CallBackContext c;
                if (mode == HS_MODE_BLOCK) {
                    ASSERT_EQ(HS_SUCCESS, hs_scan(db, data.c_str(), data.size(),
                                                  0, scratch, record_cb, &c));
                } else if (mode == HS_MODE_STREAM) {
                    hs_stream_t *stream = nullptr;
                    ASSERT_EQ(HS_SUCCESS, hs_open_stream(db, 0, &stream));
                    ASSERT_EQ(HS_SUCCESS,
                              hs_scan_stream(stream, data.c_str(), data.size(),
                                             0, scratch, record_cb, &c));
                    ASSERT_EQ(HS_SUCCESS,
                              hs_close_stream(stream, scratch, record_cb, &c));
                } else {
                    const char *ptrs[1] = {data.c_str()};
                    const unsigned lens[1] = {(unsigned)data.size()};
                    ASSERT_EQ(HS_SUCCESS,
                              hs_scan_vector(db, ptrs, lens, 1, 0, scratch,
                                             record_cb, &c));
                }
                ASSERT_EQ(3U, c.matches.size());
                // Combination id=0 must be flushed at offset 2 after both 1 & 2
                EXPECT_EQ(MatchRecord(2, 0), c.matches[2]);
            }

            ASSERT_EQ(HS_SUCCESS, hs_free_scratch(scratch));
            hs_free_database(db);
        }
    }
}

TEST(LogicalCombination, PurelyNegativeWithExhaustedStream) {
    hs_expr_ext max2{};
    max2.flags = HS_EXT_FLAG_MAX_OFFSET;
    max2.max_offset = 2;

    hs_expr_ext min5{};
    min5.flags = HS_EXT_FLAG_MIN_OFFSET;
    min5.min_offset = 5;

    hs_expr_ext max4{};
    max4.flags = HS_EXT_FLAG_MAX_OFFSET;
    max4.max_offset = 4;

    for (unsigned cflag :
         {HS_FLAG_COMBINATION, HS_FLAG_COMBINATION | HS_FLAG_SINGLEMATCH}) {
        // !1 where 1 has max_offset=2 -> stream exhausts early, must still
        // report !1 at total stream offset.
        {
            vector<pattern> pats = {
                pattern("!1", cflag, 0),
                pattern("01", HS_FLAG_SINGLEMATCH, 1, max2),
            };
            runCombTestAllModes(pats, "xxxxxx", {MatchRecord(6, 0)});
            runCombTestAllModes(pats, "01xxxx", {MatchRecord(2, 1)});
            runCombTestAllModes(pats, "", {MatchRecord(0, 0)});
        }

        // Purely negative with combo min_offset=5
        {
            vector<pattern> pats = {
                pattern("!1", cflag, 0, min5),
                pattern("01", HS_FLAG_SINGLEMATCH, 1, max2),
            };
            runCombTestAllModes(pats, "xxxx", {});
            runCombTestAllModes(pats, "xxxxxx", {MatchRecord(6, 0)});
        }

        // Purely negative with combo max_offset=4
        {
            vector<pattern> pats = {
                pattern("!1", cflag, 0, max4),
                pattern("01", HS_FLAG_SINGLEMATCH, 1, max2),
            };
            runCombTestAllModes(pats, "xxxx", {MatchRecord(4, 0)});
            runCombTestAllModes(pats, "xxxxxx", {});
        }
    }

    // Verify stream compress/expand preserves offset & lvec after exhaustion
    {
        hs_expr_ext min10{};
        min10.flags = HS_EXT_FLAG_MIN_OFFSET;
        min10.min_offset = 10;

        vector<pattern> pats = {
            pattern("!1", HS_FLAG_COMBINATION, 0, min10),
            pattern("01", HS_FLAG_SINGLEMATCH, 1, max2),
        };
        hs_database_t *db = buildDB(pats, HS_MODE_STREAM);
        ASSERT_NE(nullptr, db);
        hs_scratch_t *scratch = nullptr;
        ASSERT_EQ(HS_SUCCESS, hs_alloc_scratch(db, &scratch));

        hs_stream_t *stream = nullptr;
        ASSERT_EQ(HS_SUCCESS, hs_open_stream(db, 0, &stream));
        CallBackContext c;
        ASSERT_EQ(HS_SUCCESS,
                  hs_scan_stream(stream, "xxxx", 4, 0, scratch, record_cb, &c));

        size_t used = 0;
        vector<char> buf(4096);
        ASSERT_EQ(HS_SUCCESS,
                  hs_compress_stream(stream, buf.data(), buf.size(), &used));
        ASSERT_EQ(HS_SUCCESS, hs_close_stream(stream, scratch, nullptr, nullptr));

        hs_stream_t *stream2 = nullptr;
        ASSERT_EQ(HS_SUCCESS, hs_expand_stream(db, &stream2, buf.data(), used));
        ASSERT_EQ(HS_SUCCESS, hs_scan_stream(stream2, "yyyyyyyy", 8, 0, scratch,
                                             record_cb, &c));
        ASSERT_EQ(HS_SUCCESS, hs_close_stream(stream2, scratch, record_cb, &c));
        EXPECT_EQ(vector<MatchRecord>({MatchRecord(12, 0)}), c.matches);

        ASSERT_EQ(HS_SUCCESS, hs_free_scratch(scratch));
        hs_free_database(db);
    }
}

TEST(LogicalCombination, PurelyNegativeShortAndEmptyBuffer) {
    for (unsigned cflag :
         {HS_FLAG_COMBINATION, HS_FLAG_COMBINATION | HS_FLAG_SINGLEMATCH}) {
        vector<pattern> pats = {
            pattern("!1", cflag, 0),
            pattern("0123", HS_FLAG_SINGLEMATCH, 1),
        };
        runCombTestAllModes(pats, "", {MatchRecord(0, 0)});
        runCombTestAllModes(pats, "ab", {MatchRecord(2, 0)});
        runCombTestAllModes(pats, "0123", {MatchRecord(4, 1)});
    }
}

TEST(LogicalCombination, PurelyNegativeSoleOutfix) {
    for (unsigned cflag :
         {HS_FLAG_COMBINATION, HS_FLAG_COMBINATION | HS_FLAG_SINGLEMATCH}) {
        // Full Rose with anchored prefix NFA
        {
            vector<pattern> pats = {
                pattern("!1", cflag, 0),
                pattern("^a.*b", HS_FLAG_SINGLEMATCH, 1),
            };
            runCombTestAllModes(pats, "xxxx", {MatchRecord(4, 0)});
            runCombTestAllModes(pats, "axxb", {MatchRecord(4, 1)});
        }
        // True ROSE_RUNTIME_SINGLE_OUTFIX engine
        {
            vector<pattern> pats = {
                pattern("!1", cflag, 0),
                pattern("^[a-z]+[0-9]+", HS_FLAG_SINGLEMATCH, 1),
            };
            runCombTestAllModes(pats, "1234", {MatchRecord(4, 0)});
            runCombTestAllModes(pats, "ab12!", {MatchRecord(3, 1)});
            runCombTestAllModes(pats, "abcd!", {MatchRecord(5, 0)});
            runCombTestAllModes(pats, "", {MatchRecord(0, 0)});
        }
    }
}

TEST(LogicalCombination, TerminateInCombinationCallback) {
    hs_expr_ext max2{};
    max2.flags = HS_EXT_FLAG_MAX_OFFSET;
    max2.max_offset = 2;

    vector<pattern> pats = {
        pattern("1 & 2", HS_FLAG_COMBINATION | HS_FLAG_SINGLEMATCH, 0),
        pattern("01", HS_FLAG_SINGLEMATCH, 1, max2),
        pattern("23", HS_FLAG_SINGLEMATCH, 2),
    };

    // Block mode: halt on combination id=0
    {
        hs_database_t *db = buildDB(pats, HS_MODE_BLOCK);
        ASSERT_NE(nullptr, db);
        hs_scratch_t *scratch = nullptr;
        ASSERT_EQ(HS_SUCCESS, hs_alloc_scratch(db, &scratch));
        HaltOnIdContext c;
        c.halt_id = 0;
        EXPECT_EQ(HS_SCAN_TERMINATED,
                  hs_scan(db, "0123", 4, 0, scratch, halt_on_id_cb, &c));
        EXPECT_EQ(3U, c.matches.size());
        ASSERT_EQ(HS_SUCCESS, hs_free_scratch(scratch));
        hs_free_database(db);
    }

    // Stream mode: halt on combination id=0 flushed on can_never_match
    {
        hs_database_t *db = buildDB(pats, HS_MODE_STREAM);
        ASSERT_NE(nullptr, db);
        hs_scratch_t *scratch = nullptr;
        ASSERT_EQ(HS_SUCCESS, hs_alloc_scratch(db, &scratch));
        hs_stream_t *stream = nullptr;
        ASSERT_EQ(HS_SUCCESS, hs_open_stream(db, 0, &stream));
        HaltOnIdContext c;
        c.halt_id = 0;
        EXPECT_EQ(HS_SCAN_TERMINATED,
                  hs_scan_stream(stream, "0123", 4, 0, scratch, halt_on_id_cb, &c));
        EXPECT_EQ(HS_SCAN_TERMINATED,
                  hs_scan_stream(stream, "4567", 4, 0, scratch, halt_on_id_cb, &c));
        EXPECT_EQ(HS_SUCCESS, hs_close_stream(stream, scratch, halt_on_id_cb, &c));
        EXPECT_EQ(3U, c.matches.size());
        ASSERT_EQ(HS_SUCCESS, hs_free_scratch(scratch));
        hs_free_database(db);
    }

    // Vectored mode: halt on combination id=0
    {
        hs_database_t *db = buildDB(pats, HS_MODE_VECTORED);
        ASSERT_NE(nullptr, db);
        hs_scratch_t *scratch = nullptr;
        ASSERT_EQ(HS_SUCCESS, hs_alloc_scratch(db, &scratch));
        HaltOnIdContext c;
        c.halt_id = 0;
        const char *ptrs[2] = {"01", "23"};
        const unsigned lens[2] = {2, 2};
        EXPECT_EQ(HS_SCAN_TERMINATED,
                  hs_scan_vector(db, ptrs, lens, 2, 0, scratch, halt_on_id_cb, &c));
        EXPECT_EQ(3U, c.matches.size());
        ASSERT_EQ(HS_SUCCESS, hs_free_scratch(scratch));
        hs_free_database(db);
    }

    // Vacuous boundary report termination in block mode must not run lastFlushComb
    {
        vector<pattern> vpats = {
            pattern("!2", HS_FLAG_COMBINATION | HS_FLAG_SINGLEMATCH, 0),
            pattern("^", HS_FLAG_SINGLEMATCH | HS_FLAG_ALLOWEMPTY, 1),
            pattern("01", HS_FLAG_SINGLEMATCH, 2),
        };
        hs_database_t *db = buildDB(vpats, HS_MODE_BLOCK);
        ASSERT_NE(nullptr, db);
        hs_scratch_t *scratch = nullptr;
        ASSERT_EQ(HS_SUCCESS, hs_alloc_scratch(db, &scratch));

        HaltOnIdContext c;
        c.halt_id = 1;
        EXPECT_EQ(HS_SCAN_TERMINATED,
                  hs_scan(db, "xxxx", 4, 0, scratch, halt_on_id_cb, &c));
        EXPECT_EQ(vector<MatchRecord>({MatchRecord(0, 1)}), c.matches);

        c.matches.clear();
        EXPECT_EQ(HS_SCAN_TERMINATED,
                  hs_scan(db, "", 0, 0, scratch, halt_on_id_cb, &c));
        EXPECT_EQ(vector<MatchRecord>({MatchRecord(0, 1)}), c.matches);

        ASSERT_EQ(HS_SUCCESS, hs_free_scratch(scratch));
        hs_free_database(db);
    }
}

TEST(LogicalCombination, HighlanderMismatchCompileError) {
    const char *expr[] = {"01", "23", "abc", "1 & 2"};
    const unsigned ids[] = {1, 2, 10, 10};

    // Regular without SINGLEMATCH, combination with SINGLEMATCH
    {
        const unsigned flags[] = {0, 0, 0,
                                  HS_FLAG_COMBINATION | HS_FLAG_SINGLEMATCH};
        hs_database_t *db = nullptr;
        hs_compile_error_t *cerr = nullptr;
        hs_error_t err = hs_compile_multi(expr, flags, ids, 4, HS_MODE_BLOCK,
                                          nullptr, &db, &cerr);
        EXPECT_EQ(HS_COMPILER_ERROR, err);
        EXPECT_EQ(nullptr, db);
        hs_free_compile_error(cerr);
    }

    // Regular with SINGLEMATCH, combination without SINGLEMATCH
    {
        const unsigned flags[] = {0, 0, HS_FLAG_SINGLEMATCH,
                                  HS_FLAG_COMBINATION};
        hs_database_t *db = nullptr;
        hs_compile_error_t *cerr = nullptr;
        hs_error_t err = hs_compile_multi(expr, flags, ids, 4, HS_MODE_BLOCK,
                                          nullptr, &db, &cerr);
        EXPECT_EQ(HS_COMPILER_ERROR, err);
        EXPECT_EQ(nullptr, db);
        hs_free_compile_error(cerr);
    }
}

TEST(LogicalCombination, MixedCombinationsWithSingleMatchOperands) {
    hs_expr_ext max2{};
    max2.flags = HS_EXT_FLAG_MAX_OFFSET;
    max2.max_offset = 2;

    vector<pattern> pats = {
        pattern("1 & 2", HS_FLAG_COMBINATION | HS_FLAG_SINGLEMATCH, 10),
        pattern("1 | 2", HS_FLAG_COMBINATION, 11),
        pattern("!1 & !2", HS_FLAG_COMBINATION, 12),
        pattern("01", HS_FLAG_SINGLEMATCH, 1, max2),
        pattern("23", HS_FLAG_SINGLEMATCH, 2),
    };

    runCombTestAllModes(
        pats, "012345",
        {MatchRecord(2, 1), MatchRecord(2, 11), MatchRecord(4, 2),
         MatchRecord(4, 10), MatchRecord(4, 11)});
    runCombTestAllModes(pats, "xxxxxx", {MatchRecord(6, 12)});
}

TEST(LogicalCombination, SoleOutfixPositiveAndMultiOperand) {
    for (unsigned cflag :
         {HS_FLAG_COMBINATION, HS_FLAG_COMBINATION | HS_FLAG_SINGLEMATCH}) {
        // Single-operand ROSE_RUNTIME_SINGLE_OUTFIX
        {
            vector<pattern> pats = {
                pattern("1 & 1", cflag, 0),
                pattern("^[a-z]+[0-9]+", HS_FLAG_SINGLEMATCH, 1),
            };
            runCombTestAllModes(pats, "ab1",
                                {MatchRecord(3, 1), MatchRecord(3, 0)});
            runCombTestAllModes(pats, "ab12!",
                                {MatchRecord(3, 1), MatchRecord(3, 0)});
            runCombTestAllModes(pats, "1234", {});
        }
        // Two-operand merged ROSE_RUNTIME_SINGLE_OUTFIX
        {
            vector<pattern> pats = {
                pattern("1 & 2", cflag, 0),
                pattern("^[a-z]+[0-9]", HS_FLAG_SINGLEMATCH, 1),
                pattern("^[a-z]+[0-9][A-Z]", HS_FLAG_SINGLEMATCH, 2),
            };
            runCombTestAllModes(
                pats, "ab1A",
                {MatchRecord(3, 1), MatchRecord(4, 2), MatchRecord(4, 0)});
            runCombTestAllModes(
                pats, "ab1A!!!!",
                {MatchRecord(3, 1), MatchRecord(4, 2), MatchRecord(4, 0)});
            runCombTestAllModes(pats, "ab1z", {MatchRecord(3, 1)});
        }
    }
}

TEST(LogicalCombination, StreamScratchSwitchAndInterleavedStreams) {
    hs_expr_ext max2{};
    max2.flags = HS_EXT_FLAG_MAX_OFFSET;
    max2.max_offset = 2;

    // 1. PURE_LITERAL (Issue #357 Case 1): scratch switch on close +
    //    interleaved streams on same scratch
    {
        vector<pattern> pats = {
            pattern("1 & 2", HS_FLAG_COMBINATION, 0),
            pattern("01", HS_FLAG_SINGLEMATCH, 1),
            pattern("23", HS_FLAG_SINGLEMATCH, 2),
        };
        hs_database_t *db = buildDB(pats, HS_MODE_STREAM);
        ASSERT_NE(nullptr, db);
        hs_scratch_t *s1 = nullptr, *s2 = nullptr;
        ASSERT_EQ(HS_SUCCESS, hs_alloc_scratch(db, &s1));
        ASSERT_EQ(HS_SUCCESS, hs_clone_scratch(s1, &s2));

        // Scan on s1, close on fresh s2
        {
            hs_stream_t *st = nullptr;
            ASSERT_EQ(HS_SUCCESS, hs_open_stream(db, 0, &st));
            CallBackContext c;
            ASSERT_EQ(HS_SUCCESS,
                      hs_scan_stream(st, "0123", 4, 0, s1, record_cb, &c));
            ASSERT_EQ(HS_SUCCESS, hs_close_stream(st, s2, record_cb, &c));
            EXPECT_EQ(vector<MatchRecord>({MatchRecord(2, 1), MatchRecord(4, 2),
                                           MatchRecord(4, 0)}),
                      c.matches);
        }

        // Interleaved streams on same scratch s1
        {
            hs_stream_t *st1 = nullptr, *st2 = nullptr;
            ASSERT_EQ(HS_SUCCESS, hs_open_stream(db, 0, &st1));
            ASSERT_EQ(HS_SUCCESS, hs_open_stream(db, 0, &st2));
            CallBackContext c1, c2;
            ASSERT_EQ(HS_SUCCESS,
                      hs_scan_stream(st1, "01", 2, 0, s1, record_cb, &c1));
            ASSERT_EQ(HS_SUCCESS, hs_scan_stream(st2, "xxxxxxxx01", 10, 0, s1,
                                                 record_cb, &c2));
            ASSERT_EQ(HS_SUCCESS,
                      hs_scan_stream(st1, "23", 2, 0, s1, record_cb, &c1));
            ASSERT_EQ(HS_SUCCESS, hs_close_stream(st1, s1, record_cb, &c1));
            ASSERT_EQ(HS_SUCCESS,
                      hs_scan_stream(st2, "23", 2, 0, s1, record_cb, &c2));
            ASSERT_EQ(HS_SUCCESS, hs_close_stream(st2, s1, record_cb, &c2));
            EXPECT_EQ(vector<MatchRecord>({MatchRecord(2, 1), MatchRecord(4, 2),
                                           MatchRecord(4, 0)}),
                      c1.matches);
            EXPECT_EQ(vector<MatchRecord>({MatchRecord(10, 1),
                                           MatchRecord(12, 2),
                                           MatchRecord(12, 0)}),
                      c2.matches);
        }

        ASSERT_EQ(HS_SUCCESS, hs_free_scratch(s1));
        ASSERT_EQ(HS_SUCCESS, hs_free_scratch(s2));
        hs_free_database(db);
    }

    // 2. SINGLE_OUTFIX: match in chunk 1 on s1, die in chunk 2 on fresh s2;
    //    and 2-operand close on fresh s2
    {
        vector<pattern> pats = {
            pattern("1 & 1", HS_FLAG_COMBINATION, 0),
            pattern("^[a-z]+[0-9]+", HS_FLAG_SINGLEMATCH, 1),
        };
        hs_database_t *db = buildDB(pats, HS_MODE_STREAM);
        ASSERT_NE(nullptr, db);
        hs_scratch_t *s1 = nullptr, *s2 = nullptr;
        ASSERT_EQ(HS_SUCCESS, hs_alloc_scratch(db, &s1));
        ASSERT_EQ(HS_SUCCESS, hs_clone_scratch(s1, &s2));

        hs_stream_t *st = nullptr;
        ASSERT_EQ(HS_SUCCESS, hs_open_stream(db, 0, &st));
        CallBackContext c;
        ASSERT_EQ(HS_SUCCESS,
                  hs_scan_stream(st, "ab1", 3, 0, s1, record_cb, &c));
        ASSERT_EQ(HS_SUCCESS,
                  hs_scan_stream(st, "!!!", 3, 0, s2, record_cb, &c));
        ASSERT_EQ(HS_SUCCESS, hs_close_stream(st, s2, record_cb, &c));
        EXPECT_EQ(vector<MatchRecord>({MatchRecord(3, 1), MatchRecord(3, 0)}),
                  c.matches);

        ASSERT_EQ(HS_SUCCESS, hs_free_scratch(s1));
        ASSERT_EQ(HS_SUCCESS, hs_free_scratch(s2));
        hs_free_database(db);
    }

    {
        vector<pattern> pats = {
            pattern("1 & 2", HS_FLAG_COMBINATION, 0),
            pattern("^[a-z]+[0-9]", HS_FLAG_SINGLEMATCH, 1),
            pattern("^[a-z]+[0-9][A-Z]", HS_FLAG_SINGLEMATCH, 2),
        };
        hs_database_t *db = buildDB(pats, HS_MODE_STREAM);
        ASSERT_NE(nullptr, db);
        hs_scratch_t *s1 = nullptr, *s2 = nullptr;
        ASSERT_EQ(HS_SUCCESS, hs_alloc_scratch(db, &s1));
        ASSERT_EQ(HS_SUCCESS, hs_clone_scratch(s1, &s2));

        hs_stream_t *st = nullptr;
        ASSERT_EQ(HS_SUCCESS, hs_open_stream(db, 0, &st));
        CallBackContext c;
        ASSERT_EQ(HS_SUCCESS,
                  hs_scan_stream(st, "ab1A", 4, 0, s1, record_cb, &c));
        ASSERT_EQ(HS_SUCCESS, hs_close_stream(st, s2, record_cb, &c));
        EXPECT_EQ(vector<MatchRecord>({MatchRecord(3, 1), MatchRecord(4, 2),
                                       MatchRecord(4, 0)}),
                  c.matches);

        ASSERT_EQ(HS_SUCCESS, hs_free_scratch(s1));
        ASSERT_EQ(HS_SUCCESS, hs_free_scratch(s2));
        hs_free_database(db);
    }

    // 3. FULL_ROSE: scratch switch on close + interleaved streams on same scratch
    {
        vector<pattern> pats = {
            pattern("1 & 2", HS_FLAG_COMBINATION, 0),
            pattern("01", HS_FLAG_SINGLEMATCH, 1, max2),
            pattern("23", 0, 2),
        };
        hs_database_t *db = buildDB(pats, HS_MODE_STREAM);
        ASSERT_NE(nullptr, db);
        hs_scratch_t *s1 = nullptr, *s2 = nullptr;
        ASSERT_EQ(HS_SUCCESS, hs_alloc_scratch(db, &s1));
        ASSERT_EQ(HS_SUCCESS, hs_clone_scratch(s1, &s2));

        // Scan on s1, close on fresh s2
        {
            hs_stream_t *st = nullptr;
            ASSERT_EQ(HS_SUCCESS, hs_open_stream(db, 0, &st));
            CallBackContext c;
            ASSERT_EQ(HS_SUCCESS,
                      hs_scan_stream(st, "0123", 4, 0, s1, record_cb, &c));
            ASSERT_EQ(HS_SUCCESS, hs_close_stream(st, s2, record_cb, &c));
            EXPECT_EQ(vector<MatchRecord>({MatchRecord(2, 1), MatchRecord(4, 2),
                                           MatchRecord(4, 0)}),
                      c.matches);
        }

        // Interleaved streams on same scratch s1
        {
            hs_stream_t *st1 = nullptr, *st2 = nullptr;
            ASSERT_EQ(HS_SUCCESS, hs_open_stream(db, 0, &st1));
            ASSERT_EQ(HS_SUCCESS, hs_open_stream(db, 0, &st2));
            CallBackContext c1, c2;
            ASSERT_EQ(HS_SUCCESS,
                      hs_scan_stream(st1, "0123", 4, 0, s1, record_cb, &c1));
            ASSERT_EQ(HS_SUCCESS, hs_scan_stream(st2, "01xxxxxxxx23", 12, 0, s1,
                                                 record_cb, &c2));
            ASSERT_EQ(HS_SUCCESS, hs_close_stream(st1, s1, record_cb, &c1));
            ASSERT_EQ(HS_SUCCESS, hs_close_stream(st2, s1, record_cb, &c2));
            EXPECT_EQ(vector<MatchRecord>({MatchRecord(2, 1), MatchRecord(4, 2),
                                           MatchRecord(4, 0)}),
                      c1.matches);
            EXPECT_EQ(vector<MatchRecord>({MatchRecord(2, 1),
                                           MatchRecord(12, 2),
                                           MatchRecord(12, 0)}),
                      c2.matches);
        }

        ASSERT_EQ(HS_SUCCESS, hs_free_scratch(s1));
        ASSERT_EQ(HS_SUCCESS, hs_free_scratch(s2));
        hs_free_database(db);
    }
}

TEST(LogicalCombination, ExhaustedStreamResetCopyExpandAndVectorHalt) {
    hs_expr_ext max2{};
    max2.flags = HS_EXT_FLAG_MAX_OFFSET;
    max2.max_offset = 2;

    // 1. hs_reset_stream / hs_reset_and_copy_stream / hs_reset_and_expand_stream
    //    on an exhausted stream with a purely negative combination
    {
        vector<pattern> pats = {
            pattern("!1", HS_FLAG_COMBINATION, 0),
            pattern("^a.*0123456789abcdef0123456789abcdef",
                    HS_FLAG_SINGLEMATCH, 1),
        };
        hs_database_t *db = buildDB(pats, HS_MODE_STREAM);
        ASSERT_NE(nullptr, db);
        hs_scratch_t *scratch = nullptr;
        ASSERT_EQ(HS_SUCCESS, hs_alloc_scratch(db, &scratch));

        hs_stream_t *st = nullptr;
        ASSERT_EQ(HS_SUCCESS, hs_open_stream(db, 0, &st));
        CallBackContext c;
        ASSERT_EQ(HS_SUCCESS,
                  hs_scan_stream(st, "xx", 2, 0, scratch, record_cb, &c));
        string pad(100, 'y');
        ASSERT_EQ(HS_SUCCESS, hs_scan_stream(st, pad.c_str(), pad.size(), 0,
                                             scratch, record_cb, &c));

        // Compress exhausted stream (historyRequired > 16) and expand + reset
        size_t used = 0;
        vector<char> cbuf(4096);
        ASSERT_EQ(HS_SUCCESS,
                  hs_compress_stream(st, cbuf.data(), cbuf.size(), &used));

        hs_stream_t *st_exp = nullptr;
        ASSERT_EQ(HS_SUCCESS,
                  hs_expand_stream(db, &st_exp, cbuf.data(), used));
        CallBackContext c_exp;
        ASSERT_EQ(HS_SUCCESS,
                  hs_reset_stream(st_exp, 0, scratch, record_cb, &c_exp));
        EXPECT_EQ(vector<MatchRecord>({MatchRecord(102, 0)}), c_exp.matches);

        // Reuse expanded+reset stream for a matching input
        c_exp.matches.clear();
        string match_in = "a0123456789abcdef0123456789abcdef";
        ASSERT_EQ(HS_SUCCESS,
                  hs_scan_stream(st_exp, match_in.c_str(), match_in.size(), 0,
                                 scratch, record_cb, &c_exp));
        ASSERT_EQ(HS_SUCCESS,
                  hs_close_stream(st_exp, scratch, record_cb, &c_exp));
        EXPECT_EQ(vector<MatchRecord>({MatchRecord(match_in.size(), 1)}),
                  c_exp.matches);

        // hs_reset_and_copy_stream from exhausted st into another stream
        hs_stream_t *st_dst = nullptr;
        ASSERT_EQ(HS_SUCCESS, hs_open_stream(db, 0, &st_dst));
        ASSERT_EQ(HS_SUCCESS,
                  hs_scan_stream(st_dst, "zzz", 3, 0, scratch, record_cb, &c));
        CallBackContext c_rc;
        ASSERT_EQ(HS_SUCCESS, hs_reset_and_copy_stream(st_dst, st, scratch,
                                                       record_cb, &c_rc));
        EXPECT_EQ(vector<MatchRecord>({MatchRecord(3, 0)}), c_rc.matches);

        // hs_reset_and_expand_stream on st_dst
        CallBackContext c_re;
        ASSERT_EQ(HS_SUCCESS, hs_reset_and_expand_stream(
                                  st_dst, cbuf.data(), used, scratch, record_cb,
                                  &c_re));
        EXPECT_EQ(vector<MatchRecord>({MatchRecord(102, 0)}), c_re.matches);

        CallBackContext c_close;
        ASSERT_EQ(HS_SUCCESS,
                  hs_close_stream(st_dst, scratch, record_cb, &c_close));
        EXPECT_EQ(vector<MatchRecord>({MatchRecord(102, 0)}), c_close.matches);

        ASSERT_EQ(HS_SUCCESS, hs_close_stream(st, scratch, nullptr, nullptr));
        ASSERT_EQ(HS_SUCCESS, hs_free_scratch(scratch));
        hs_free_database(db);
    }

    // 2. hs_scan_vector callback termination on exhausted stream at EOD
    {
        vector<pattern> pats = {
            pattern("!1", HS_FLAG_COMBINATION | HS_FLAG_SINGLEMATCH, 0),
            pattern("01", HS_FLAG_SINGLEMATCH, 1, max2),
        };
        hs_database_t *db = buildDB(pats, HS_MODE_VECTORED);
        ASSERT_NE(nullptr, db);
        hs_scratch_t *scratch = nullptr;
        ASSERT_EQ(HS_SUCCESS, hs_alloc_scratch(db, &scratch));

        HaltOnIdContext c;
        c.halt_id = 0;
        const char *ptrs[2] = {"xxxx", "yyyy"};
        const unsigned lens[2] = {4, 4};
        EXPECT_EQ(HS_SCAN_TERMINATED,
                  hs_scan_vector(db, ptrs, lens, 2, 0, scratch, halt_on_id_cb,
                                 &c));
        EXPECT_EQ(vector<MatchRecord>({MatchRecord(8, 0)}), c.matches);

        ASSERT_EQ(HS_SUCCESS, hs_free_scratch(scratch));
        hs_free_database(db);
    }
}

TEST(LogicalCombination, EodAnchoredComboMaxOffsetAndSmallWrite) {
    hs_expr_ext max2{};
    max2.flags = HS_EXT_FLAG_MAX_OFFSET;
    max2.max_offset = 2;

    // 1. EOD boundary (\z) operand + max_offset operand
    {
        vector<pattern> pats = {
            pattern("1 & 2", HS_FLAG_COMBINATION, 0),
            pattern("01", HS_FLAG_SINGLEMATCH, 1, max2),
            pattern("\\z", HS_FLAG_SINGLEMATCH | HS_FLAG_ALLOWEMPTY, 2),
        };
        runCombTestAllModes(
            pats, "0123",
            {MatchRecord(2, 1), MatchRecord(4, 2), MatchRecord(4, 0)});
    }

    // 2. EOD literal (23\z) operand + max_offset operand
    {
        vector<pattern> pats = {
            pattern("1 & 2", HS_FLAG_COMBINATION, 0),
            pattern("01", HS_FLAG_SINGLEMATCH, 1, max2),
            pattern("23\\z", HS_FLAG_SINGLEMATCH, 2),
        };
        runCombTestAllModes(
            pats, "0123",
            {MatchRecord(2, 1), MatchRecord(4, 2), MatchRecord(4, 0)});
    }

    // 3. Combination itself has HS_FLAG_SINGLEMATCH + max_offset
    {
        vector<pattern> pats = {
            pattern("1 & 2", HS_FLAG_COMBINATION | HS_FLAG_SINGLEMATCH, 0,
                    max2),
            pattern("01", HS_FLAG_SINGLEMATCH, 1, max2),
            pattern("23", HS_FLAG_SINGLEMATCH, 2),
        };
        runCombTestAllModes(pats, "0123",
                            {MatchRecord(2, 1), MatchRecord(4, 2)});
    }

    // 4. Block mode smallWrite engine with SINGLEMATCH regex operands
    {
        vector<pattern> pats = {
            pattern("1 & 2", HS_FLAG_COMBINATION, 0),
            pattern("0[01]1", HS_FLAG_SINGLEMATCH, 1),
            pattern("2[23]3", HS_FLAG_SINGLEMATCH, 2),
        };
        runCombTestAllModes(
            pats, "011233",
            {MatchRecord(3, 1), MatchRecord(6, 2), MatchRecord(6, 0)});
    }
}

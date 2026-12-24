/*
 * Copyright (c) 2015-2021, Intel Corporation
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

#include "config.h"

#include "hs.h"
#include "compiler/compiler.h"
#include "crc32.h"
#include "database.h"
#include "ue2common.h"
#include "util/arch.h"
#include "util/target_info.h"

#include "gtest/gtest.h"

#include <array>

using namespace ue2;

TEST(DB, flagsToPlatform) {
    hs_platform_info p;
    memset(&p, 0, sizeof(p));

    p.cpu_features = 0;

#if defined(HAVE_AVX2)
    p.cpu_features |= HS_CPU_FEATURES_AVX2;
#endif

#if defined(HAVE_AVX512)
    p.cpu_features |= HS_CPU_FEATURES_AVX512;
#endif

#if defined(HAVE_AVX512VBMI)
    p.cpu_features |= HS_CPU_FEATURES_AVX512VBMI;
#endif

    platform_t pp = target_to_platform(target_t(p));
    // the vector length is not a flag, see vectorLength below
    ASSERT_EQ(pp & ((1ULL << HS_PLATFORM_SVE_VL_SHIFT) - 1), hs_current_platform);
}

// A database made for longer SVE vectors than the host has can use engines that
// do not work here, so it must be rejected.
TEST(DB, vectorLength) {
    hs_database_t *db = nullptr;
    hs_compile_error_t *compile_err = nullptr;
    ASSERT_EQ(HS_SUCCESS, hs_compile("foo.*bar", 0, HS_MODE_BLOCK, nullptr, &db,
                                     &compile_err));

    char *bytes = nullptr;
    size_t length = 0;
    ASSERT_EQ(HS_SUCCESS, hs_serialize_database(db, &bytes, &length));
    hs_free_database(db);

    // The platform word follows the magic, version and length words.
    char *platform = bytes + 3 * sizeof(u32);
    u64a p;
    memcpy(&p, platform, sizeof(p));

#ifdef HAVE_SVE
    const u64a host_vl = svcntb() / 16;
#else
    const u64a host_vl = 0;
#endif
    EXPECT_EQ(host_vl, p >> HS_PLATFORM_SVE_VL_SHIFT);

    for (u64a vl = 0; vl <= 32; vl++) {
        u64a q = (p & ((1ULL << HS_PLATFORM_SVE_VL_SHIFT) - 1)) |
                 (vl << HS_PLATFORM_SVE_VL_SHIFT);
        memcpy(platform, &q, sizeof(q));

        hs_error_t err = hs_deserialize_database(bytes, length, &db);
        EXPECT_EQ(vl > host_vl ? HS_DB_PLATFORM_ERROR : HS_SUCCESS, err)
            << "vl=" << vl;
        if (err == HS_SUCCESS) {
            hs_free_database(db);
        }
    }

    free(bytes);
}

TEST(CRC, alignments) {
    std::array<u8, 4096> a;
    a.fill('a');

    // test the crc32c function at different alignments
    for (u8 i = 0; i < 32; i++) {
        u32 crc = Crc32c_ComputeBuf(0, reinterpret_cast<u8 *>(a.data()) + i, 4000);
        ASSERT_EQ(crc, 0x94f04377U);
    }
}

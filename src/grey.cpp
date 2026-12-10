/*
 * Copyright (c) 2015-2018, Intel Corporation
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

#include "grey.h"
#include "ue2common.h"

#include <algorithm>
#include <cstdlib> // exit
#include <string>
#include <vector>

#define DEFAULT_MAX_HISTORY 110

using namespace std;

namespace ue2 {

Grey::Grey(void) :
                   optimiseComponentTree(true),
                   calcComponents(true),
                   performGraphSimplification(true),
                   prefilterReductions(true),
                   removeEdgeRedundancy(true),
                   allowGough(true),
                   allowHaigLit(true),
                   allowLitHaig(true),
                   allowLbr(true),
                   allowMcClellan(true),
                   allowSheng(true),
                   allowMcSheng(true),
                   allowPuff(true),
                   allowLiteral(true),
                   allowViolet(true),
                   allowExtendedNFA(true), /* bounded repeats of course */
                   allowLimExNFA(true),
                   allowAnchoredAcyclic(true),
                   allowSmallLiteralSet(true),
                   allowCastle(true),
                   allowDecoratedLiteral(true),
                   allowApproximateMatching(true),
                   allowNoodle(true),
                   fdrAllowTeddy(true),
                   fdrAllowFlood(true),
                   violetAvoidSuffixes(true),
                   violetAvoidWeakInfixes(true),
                   violetDoubleCut(true),
                   violetExtractStrongLiterals(true),
                   violetLiteralChains(true),
                   violetDoubleCutLiteralLen(3),
                   violetEarlyCleanLiteralLen(6),
                   puffImproveHead(true),
                   castleExclusive(true),
                   mergeSEP(true), /* short exhaustible passthroughs */
                   mergeRose(true), // roses inside rose
                   mergeSuffixes(true), // suffix nfas inside rose
                   mergeOutfixes(true),
                   onlyOneOutfix(false),
                   allowShermanStates(true),
                   allowMcClellan8(true),
                   allowWideStates(true), // enable wide state for McClellan8
                   highlanderPruneDFA(true),
                   minimizeDFA(true),
                   accelerateDFA(true),
                   accelerateNFA(true),
                   reverseAccelerate(true),
                   squashNFA(true),
                   compressNFAState(true),
                   numberNFAStatesWrong(false), /* debugging only */
                   highlanderSquash(true),
                   allowZombies(true),
                   floodAsPuffette(false),
                   nfaForceSize(0),
                   maxHistoryAvailable(DEFAULT_MAX_HISTORY),
                   minHistoryAvailable(0), /* debugging only */
                   maxAnchoredRegion(63), /* for rose's atable to run over */
                   minRoseLiteralLength(3),
                   minRoseNetflowLiteralLength(2),
                   maxRoseNetflowEdges(50000), /* otherwise no netflow pass. */
                   maxEditDistance(16),
                   minExtBoundedRepeatSize(32),
                   goughCopyPropagate(true),
                   goughRegisterAllocate(true),
                   shortcutLiterals(true),
                   roseGraphReduction(true),
                   roseRoleAliasing(true),
                   roseMasks(true),
                   roseConvertFloodProneSuffixes(true),
                   roseMergeRosesDuringAliasing(true),
                   roseMultiTopRoses(true),
                   roseHamsterMasks(true),
                   roseLookaroundMasks(true),
                   roseMcClellanPrefix(1),
                   roseMcClellanSuffix(1),
                   roseMcClellanOutfix(2),
                   roseTransformDelay(true),
                   earlyMcClellanPrefix(true),
                   earlyMcClellanInfix(true),
                   earlyMcClellanSuffix(true),
                   allowCountingMiracles(true),
                   allowSomChain(true),
                   somMaxRevNfaLength(126),
                   hamsterAccelForward(true),
                   hamsterAccelReverse(false),
                   miracleHistoryBonus(16),
                   equivalenceEnable(true),

                   allowSmallWrite(true), // McClellan dfas for small patterns
                   allowSmallWriteSheng(false), // allow use of Sheng for SMWR

                   smallWriteLargestBuffer(70), // largest buffer that can be
                                                // considered a small write
                                                // all blocks larger than this
                                                // are given to rose &co
                   smallWriteLargestBufferBad(35),
                   limitSmallWriteOutfixSize(1048576), // 1 MB
                   smallWriteMaxPatterns(10000),
                   smallWriteMaxLiterals(10000),
                   smallWriteMergeBatchSize(20),
                   allowTamarama(true), // Tamarama engine
                   tamaChunkSize(100),
                   dumpFlags(0),
                   limitPatternCount(8000000), // 8M patterns
                   limitPatternLength(16000),  // 16K bytes
                   limitGraphVertices(500000), // 500K vertices
                   limitGraphEdges(1000000), // 1M edges
                   limitReportCount(4*8000000),
                   limitLiteralCount(8000000), // 8M literals
                   limitLiteralLength(16000),
                   limitLiteralMatcherChars(1073741824), // 1 GB
                   limitLiteralMatcherSize(1073741824), // 1 GB
                   limitRoseRoleCount(4*8000000),
                   limitRoseEngineCount(8000000), // 8M engines
                   limitRoseAnchoredSize(1073741824), // 1 GB
                   limitEngineSize(1073741824), // 1 GB
                   limitDFASize(1073741824), // 1 GB
                   limitNFASize(1048576), // 1 MB
                   limitLBRSize(1048576), // 1 MB
                   limitApproxMatchingVertices(5000)
{
    assert(maxAnchoredRegion < 64); /* a[lm]_log_sum have limited capacity */
}

} // namespace ue2

#ifndef RELEASE_BUILD

#include <boost/lexical_cast.hpp>
using boost::lexical_cast;

namespace ue2 {

namespace {
struct GreyOption {
    const char *name;
    bool Grey::*bool_member;
    u32 Grey::*u32_member;

    constexpr GreyOption(const char *n, bool Grey::*m)
        : name(n), bool_member(m), u32_member(nullptr) {}
    constexpr GreyOption(const char *n, u32 Grey::*m)
        : name(n), bool_member(nullptr), u32_member(m) {}
};

#define G_OPT(k) GreyOption(#k, &Grey::k)
const GreyOption kGreyOptions[] = {
    G_OPT(optimiseComponentTree),
    G_OPT(calcComponents),
    G_OPT(performGraphSimplification),
    G_OPT(prefilterReductions),
    G_OPT(removeEdgeRedundancy),
    G_OPT(allowGough),
    G_OPT(allowHaigLit),
    G_OPT(allowLitHaig),
    G_OPT(allowLbr),
    G_OPT(allowMcClellan),
    G_OPT(allowSheng),
    G_OPT(allowMcSheng),
    G_OPT(allowPuff),
    G_OPT(allowLiteral),
    G_OPT(allowViolet),
    G_OPT(allowExtendedNFA),
    G_OPT(allowLimExNFA),
    G_OPT(allowAnchoredAcyclic),
    G_OPT(allowSmallLiteralSet),
    G_OPT(allowCastle),
    G_OPT(allowDecoratedLiteral),
    G_OPT(allowNoodle),
    G_OPT(allowApproximateMatching),
    G_OPT(fdrAllowTeddy),
    G_OPT(fdrAllowFlood),
    G_OPT(violetAvoidSuffixes),
    G_OPT(violetAvoidWeakInfixes),
    G_OPT(violetDoubleCut),
    G_OPT(violetExtractStrongLiterals),
    G_OPT(violetLiteralChains),
    G_OPT(violetDoubleCutLiteralLen),
    G_OPT(violetEarlyCleanLiteralLen),
    G_OPT(puffImproveHead),
    G_OPT(castleExclusive),
    G_OPT(mergeSEP),
    G_OPT(mergeRose),
    G_OPT(mergeSuffixes),
    G_OPT(mergeOutfixes),
    G_OPT(onlyOneOutfix),
    G_OPT(allowShermanStates),
    G_OPT(allowMcClellan8),
    G_OPT(allowWideStates),
    G_OPT(highlanderPruneDFA),
    G_OPT(minimizeDFA),
    G_OPT(accelerateDFA),
    G_OPT(accelerateNFA),
    G_OPT(reverseAccelerate),
    G_OPT(squashNFA),
    G_OPT(compressNFAState),
    G_OPT(numberNFAStatesWrong),
    G_OPT(allowZombies),
    G_OPT(floodAsPuffette),
    G_OPT(nfaForceSize),
    G_OPT(highlanderSquash),
    G_OPT(maxHistoryAvailable),
    G_OPT(minHistoryAvailable),
    G_OPT(maxAnchoredRegion),
    G_OPT(minRoseLiteralLength),
    G_OPT(minRoseNetflowLiteralLength),
    G_OPT(maxRoseNetflowEdges),
    G_OPT(maxEditDistance),
    G_OPT(minExtBoundedRepeatSize),
    G_OPT(goughCopyPropagate),
    G_OPT(goughRegisterAllocate),
    G_OPT(shortcutLiterals),
    G_OPT(roseGraphReduction),
    G_OPT(roseRoleAliasing),
    G_OPT(roseMasks),
    G_OPT(roseConvertFloodProneSuffixes),
    G_OPT(roseMergeRosesDuringAliasing),
    G_OPT(roseMultiTopRoses),
    G_OPT(roseHamsterMasks),
    G_OPT(roseLookaroundMasks),
    G_OPT(roseMcClellanPrefix),
    G_OPT(roseMcClellanSuffix),
    G_OPT(roseMcClellanOutfix),
    G_OPT(roseTransformDelay),
    G_OPT(earlyMcClellanPrefix),
    G_OPT(earlyMcClellanInfix),
    G_OPT(earlyMcClellanSuffix),
    G_OPT(allowSomChain),
    G_OPT(allowCountingMiracles),
    G_OPT(somMaxRevNfaLength),
    G_OPT(hamsterAccelForward),
    G_OPT(hamsterAccelReverse),
    G_OPT(miracleHistoryBonus),
    G_OPT(equivalenceEnable),
    G_OPT(allowSmallWrite),
    G_OPT(allowSmallWriteSheng),
    G_OPT(smallWriteLargestBuffer),
    G_OPT(smallWriteLargestBufferBad),
    G_OPT(limitSmallWriteOutfixSize),
    G_OPT(smallWriteMaxPatterns),
    G_OPT(smallWriteMaxLiterals),
    G_OPT(smallWriteMergeBatchSize),
    G_OPT(allowTamarama),
    G_OPT(tamaChunkSize),
    G_OPT(limitPatternCount),
    G_OPT(limitPatternLength),
    G_OPT(limitGraphVertices),
    G_OPT(limitGraphEdges),
    G_OPT(limitReportCount),
    G_OPT(limitLiteralCount),
    G_OPT(limitLiteralLength),
    G_OPT(limitLiteralMatcherChars),
    G_OPT(limitLiteralMatcherSize),
    G_OPT(limitRoseRoleCount),
    G_OPT(limitRoseEngineCount),
    G_OPT(limitRoseAnchoredSize),
    G_OPT(limitEngineSize),
    G_OPT(limitDFASize),
    G_OPT(limitNFASize),
    G_OPT(limitLBRSize),
    G_OPT(limitApproxMatchingVertices),
};
#undef G_OPT
} // namespace

void applyGreyOverrides(Grey *g, const string &s) {
    string::const_iterator p = s.begin();
    string::const_iterator pe = s.end();
    string help = "help:0";
    bool invalid_key_seen = false;
    Grey defaultg;

    if (s == "help" || s == "help:") {
        printf("Valid grey overrides:\n");
        p = help.begin();
        pe = help.end();
    }

    while (p != pe) {
        string::const_iterator ke = find(p, pe, ':');

        if (ke == pe) {
            break;
        }

        string key(p, ke);

        string::const_iterator ve = find(ke, pe, ';');

        unsigned int value = 0;
        try {
            value = lexical_cast<unsigned int>(string(ke + 1, ve));
        } catch (boost::bad_lexical_cast &e) {
            printf("Invalid grey override key %s:%s\n", key.c_str(),
                   string(ke + 1, ve).c_str());
            invalid_key_seen = true;
            break;
        }
        bool done = false;

        if (key == "help") {
            for (const auto &opt : kGreyOptions) {
                string val;
                if (opt.bool_member) {
                    val = lexical_cast<string>(defaultg.*(opt.bool_member));
                } else if (opt.u32_member) {
                    val = lexical_cast<string>(defaultg.*(opt.u32_member));
                }
                printf("\t%-30s\tdefault: %s\n", opt.name, val.c_str());
            }
        } else {
            for (const auto &opt : kGreyOptions) {
                if (key == opt.name) {
                    if (opt.bool_member) {
                        g->*(opt.bool_member) = (value != 0);
                    } else if (opt.u32_member) {
                        g->*(opt.u32_member) = value;
                    }
                    done = true;
                    break;
                }
            }
        }
        if (!done && key == "simple_som") {
            g->allowHaigLit = false;
            g->allowLitHaig = false;
            g->allowSomChain = false;
            g->somMaxRevNfaLength = 0;
            done = true;
        } else if (!done && key == "forceOutfixesNFA") {
            g->allowAnchoredAcyclic = false;
            g->allowCastle = false;
            g->allowDecoratedLiteral = false;
            g->allowGough = false;
            g->allowHaigLit = false;
            g->allowLbr = false;
            g->allowLimExNFA = true;
            g->allowLitHaig = false;
            g->allowMcClellan = false;
            g->allowPuff = false;
            g->allowLiteral = false;
            g->allowViolet = false;
            g->allowSmallLiteralSet = false;
            g->roseMasks = false;
            done = true;
        } else if (!done && key == "forceOutfixesDFA") {
            g->allowAnchoredAcyclic = false;
            g->allowCastle = false;
            g->allowDecoratedLiteral = false;
            g->allowGough = false;
            g->allowHaigLit = false;
            g->allowLbr = false;
            g->allowLimExNFA = false;
            g->allowLitHaig = false;
            g->allowMcClellan = true;
            g->allowPuff = false;
            g->allowLiteral = false;
            g->allowViolet = false;
            g->allowSmallLiteralSet = false;
            g->roseMasks = false;
            done = true;
        } else if (!done && key == "forceOutfixes") {
            g->allowAnchoredAcyclic = false;
            g->allowCastle = false;
            g->allowDecoratedLiteral = false;
            g->allowGough = true;
            g->allowHaigLit = false;
            g->allowLbr = false;
            g->allowLimExNFA = true;
            g->allowLitHaig = false;
            g->allowMcClellan = true;
            g->allowPuff = false;
            g->allowLiteral = false;
            g->allowViolet = false;
            g->allowSmallLiteralSet = false;
            g->roseMasks = false;
            done = true;
        }

        if (!done && key != "help") {
            printf("Invalid grey override key %s:%u\n", key.c_str(), value);
            invalid_key_seen = true;
        }

        p = ve;

        if (p != pe) {
            ++p;
        }
    }

    if (invalid_key_seen) {
        applyGreyOverrides(g, "help");
        exit(1);
    }

    assert(g->maxAnchoredRegion < 64); /* a[lm]_log_sum have limited capacity */
}

} // namespace ue2

#endif

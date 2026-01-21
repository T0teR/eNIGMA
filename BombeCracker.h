#pragma once

#include "EnigmaKey.h"
#include "BombeGraph.h"
#include <string>
#include <vector>

class BombeCracker {
public: 

    BombeGraph BuildCycleGraph(const std::string& ciphertext,
        const std::string& crib,
        int cribPosition);

    std::vector<EnigmaKey> FindConsistentKeys(const BombeGraph& graph);

    EnigmaKey Crack(const std::string& ciphertext,
        const std::string& crib,
        int cribPosition = 0);
};
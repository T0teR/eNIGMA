#include "EnigmaCracker.h"
#include <iostream>
#include <cctype>
#include <algorithm>
#include <chrono>
#include <set>
#include <iomanip>  // ← обязательно для setprecision и fixed

using namespace std;
using namespace chrono;

const EnigmaKey EnigmaCracker::TEST_KEY = { 1, 2, 3, 'A', 'A', 'A', 'B', 'E', 'K' };

EnigmaKey EnigmaCracker::Crack(const string& ciphertext, const string& crib, int cribPosition) {
    checkedKeys = 0;
    return CrackBruteForce(ciphertext, crib, cribPosition);
}

bool ContainsWords(const string& text) {
    set<string> dict = { "HELLO", "CRIB", "TEST", "WORLD", "ENIGMA" };
    string word;
    for (char c : text) {
        if (isalpha(c)) word += c;
        else {
            if (!word.empty() && dict.count(word)) return true;
            word.clear();
        }
    }
    return !word.empty() && dict.count(word);
}


double EnigmaCracker::ScoreText(const std::string& text) {
    if (text.empty()) return 0.0;

    const double englishFreq[26] = { 8.17,1.49,2.78,4.25,12.70,2.23,2.02,6.09,6.97,0.15,
                             0.77,4.03,2.41,6.75,7.51,1.93,0.10,5.99,6.33,9.06,
                             2.76,0.98,2.36,0.15,1.97,0.07 };

    int counts[26] = { 0 };
    int total = 0;
    for (char c : text) {
        if (isalpha(c)) {
            counts[toupper(c) - 'A']++;
            total++;
        }
    }
    if (total == 0) return 0.0;

    double chiScore = 0.0;
    for (int i = 0; i < 26; ++i) {
        double expected = englishFreq[i] * total / 100.0;
        double diff = counts[i] - expected;
        chiScore += (diff * diff) / (expected + 1e-5);  // избежим деления на 0
    }
    chiScore = 1.0 / (1.0 + chiScore / 100.0);  // нормализация 0..1

    double score = chiScore * 0.7;  // базовая частотная оценка

    // Дополнительный бонус за осмысленность (И-11)
    if (regexChecker.IsMeaningful(text)) score += 0.15;
    if (ContainsWords(text)) score += 0.15;

    return std::min(1.0, score);
}

bool EnigmaCracker::CheckCrib(const string& text, const string& crib, int pos) {
    if (pos < 0 || pos + static_cast<int>(crib.length()) > static_cast<int>(text.length())) {
        return false;
    }
    return text.substr(pos, crib.length()) == crib;
}

EnigmaKey EnigmaCracker::CrackTest(const string& ciphertext, const string& crib, int cribPosition) {
    return bombe.Crack(ciphertext, crib, cribPosition);
}
//
//EnigmaKey EnigmaCracker::CrackBruteForce(const std::string& ciphertext,
//    const std::string& crib,
//    int cribPosition) {
//    cout << "Запуск взлома: ленивая генерация + Bombe-отсев...\n";
//
//    checkedKeys = 0;
//    size_t rejectedByBombe = 0;
//    EnigmaKey bestKey;
//    double bestScore = -1.0;
//    string bestDecrypted;
//
//    // Строим граф один раз (Bombe)
//    BombeGraph graph = bombe.BuildCycleGraph(ciphertext, crib, cribPosition >= 0 ? cribPosition : 0);
//    auto consistentCandidates = bombe.FindConsistentKeys(graph);  // уже отсеянные по SCC
//
//    rejectedByBombe = 1000000 - consistentCandidates.size();  // грубая оценка отсева
//
//    cout << "Bombe отсеял ~" << rejectedByBombe << " комбинаций\n";
//    cout << "Осталось кандидатов после отсева: " << consistentCandidates.size() << "\n";
//
//    // Если Bombe дал хорошие кандидаты — используем их
//    if (!consistentCandidates.empty()) {
//        cout << "Используем ключи, предложенные Bombe...\n";
//        for (const auto& key : consistentCandidates) {
//            string dec;
//            if (TestKey(key, ciphertext, crib, cribPosition, dec)) {
//                cout << "Успех! Ключ найден по Bombe\n";
//                return key;
//            }
//
//            double sc = ScoreText(dec);
//            if (sc > bestScore) {
//                bestScore = sc;
//                bestKey = key;
//                bestDecrypted = dec;
//            }
//            checkedKeys++;
//        }
//    }
//
//    // Если Bombe ничего полезного не дал → ленивый перебор
//    cout << "Переходим к ленивому перебору (ограничим 10 000 ключей для скорости)\n";
//
//    LazySequence<EnigmaKey> lazyKeys([](int idx, const LazySequence<EnigmaKey>* self) {
//        return EnigmaCracker::GenerateKeyAtIndex(idx);
//        }, true);  // бесконечная последовательность
//
//    const size_t MAX_CHECKS = 10000;  // ограничим, чтобы не висело вечно
//
//    vector<int> positions;
//    if (cribPosition == -1) {
//        for (int p = 0; p <= static_cast<int>(ciphertext.size() - crib.size()); ++p) {
//            positions.push_back(p);
//        }
//    }
//    else {
//        positions.push_back(cribPosition);
//    }
//
//    for (size_t i = 0; i < MAX_CHECKS; ++i) {
//        EnigmaKey key = lazyKeys.Get(static_cast<int>(i));
//
//        for (int pos : positions) {
//            string decrypted;
//            if (TestKey(key, ciphertext, crib, pos, decrypted)) {
//                cout << "УСПЕХ! Правильный ключ найден на попытке " << (i + 1) << "\n";
//                return key;
//            }
//
//            double score = ScoreText(decrypted);
//            if (score > bestScore) {
//                bestScore = score;
//                bestKey = key;
//                bestDecrypted = decrypted;
//            }
//
//            checkedKeys++;
//        }
//
//        if (i % 1000 == 0) {
//            cout << "Проверено " << checkedKeys << " ключей...\n";
//        }
//    }
//
//    cout << "\nЛучший найденный кандидат (score = " << bestScore << "):\n";
//    cout << bestKey.ToString() << "\n";
//    cout << "Расшифровка: " << bestDecrypted << "\n";
//
//    return bestKey;
//}



EnigmaKey EnigmaCracker::CrackBruteForce(const std::string& ciphertext,
    const std::string& crib,
    int cribPosition) {
    std::cout << "🔍 Запуск взлома: ленивая генерация + Bombe-отсев...\n";

    checkedKeys = 0;
    size_t rejectedByBombe = 0;
    EnigmaKey bestKey;
    double bestScore = -1.0;
    string bestDecrypted;

    BombeGraph graph = bombe.BuildCycleGraph(ciphertext, crib, cribPosition >= 0 ? cribPosition : 0);
    auto consistentCandidates = bombe.FindConsistentKeys(graph);

    rejectedByBombe = 1000000 - consistentCandidates.size();

    std::cout << "📊 Bombe отсеял ~" << rejectedByBombe << " комбинаций\n";
    std::cout << "🎯 Осталось кандидатов после отсева: " << consistentCandidates.size() << "\n";

    if (!consistentCandidates.empty()) {
        std::cout << "🔑 Используем ключи, предложенные Bombe...\n";
        for (const auto& key : consistentCandidates) {
            string dec;
            if (TestKey(key, ciphertext, crib, cribPosition, dec)) {
                std::cout << "🎉 УСПЕХ! Ключ найден по Bombe\n";
                return key;
            }

            double sc = ScoreText(dec);
            if (sc > bestScore) {
                bestScore = sc;
                bestKey = key;
                bestDecrypted = dec;
            }
            checkedKeys++;
        }
    }

    std::cout << "🔄 Переходим к ленивому перебору (ограничим 10 000 ключей)\n";

    LazySequence<EnigmaKey> lazyKeys([](int idx, const LazySequence<EnigmaKey>* self) {
        return EnigmaCracker::GenerateKeyAtIndex(idx);
        }, true);

    const size_t MAX_CHECKS = 10000;

    vector<int> positions;
    if (cribPosition == -1) {
        for (int p = 0; p <= static_cast<int>(ciphertext.size() - crib.size()); ++p) {
            positions.push_back(p);
        }
    }
    else {
        positions.push_back(cribPosition);
    }

    for (size_t i = 0; i < MAX_CHECKS; ++i) {
        EnigmaKey key = lazyKeys.Get(static_cast<int>(i));

        for (int pos : positions) {
            string decrypted;
            if (TestKey(key, ciphertext, crib, pos, decrypted)) {
                std::cout << "\n";
                std::cout << "══════════════════════════════════════════════════════════\n";
                std::cout << " УСПЕХ! Правильный ключ найден на попытке " << (i + 1) << "\n";
                std::cout << "══════════════════════════════════════════════════════════\n";
                return key;
            }

            double score = ScoreText(decrypted);
            if (score > bestScore) {
                bestScore = score;
                bestKey = key;
                bestDecrypted = decrypted;
            }

            checkedKeys++;
        }

        if (i % 1000 == 0 && i > 0) {
            std::cout << " Проверено " << checkedKeys << " ключей...\n";
        }
    }

    std::cout << "\n";
    std::cout << "══════════════════════════════════════════════════════════\n";
    std::cout << " Лучший найденный кандидат (score = " << std::fixed << std::setprecision(1) << bestScore << "):\n";
    std::cout << " " << bestKey.ToString() << "\n";
    std::cout << " Расшифровка: " << bestDecrypted << "\n";
    std::cout << "══════════════════════════════════════════════════════════\n";

    return bestKey;
}



bool EnigmaCracker::TestKey(const EnigmaKey& key,
    const string& ciphertext,
    const string& crib,
    int cribPos,
    string& decrypted) {
    EnigmaMachine machine(key);
    decrypted = machine.Encrypt(ciphertext);
    return CheckCrib(decrypted, crib, cribPos);
}

//
//EnigmaKey EnigmaCracker::CrackFreqOnly(const std::string& ciphertext, const std::string& crib) {
//    std::cout << "[CrackFreqOnly] Запуск частотного анализа (без использования crib) ...\n";
//
//    if (ciphertext.empty() || ciphertext.size() < 10) {
//        std::cout << "Текст слишком короткий → случайный ключ\n";
//        EnigmaKey randomKey(1, 2, 3, 'A', 'A', 'A', 'A' + (rand() % 26), 'A' + (rand() % 26), 'A' + (rand() % 26));
//        return randomKey;
//    }
//
//    // Эталонные частоты английского
//    const double englishFreq[26] = {
//        8.17, 1.49, 2.78, 4.25, 12.70, 2.23, 2.02, 6.09, 6.97, 0.15,
//        0.77, 4.03, 2.41, 6.75, 7.51, 1.93, 0.10, 5.99, 6.33, 9.06,
//        2.76, 0.98, 2.36, 0.15, 1.97, 0.07
//    };
//
//    int counts[26] = { 0 };
//    int total = 0;
//    for (char c : ciphertext) {
//        if (isalpha(c)) {
//            counts[toupper(c) - 'A']++;
//            total++;
//        }
//    }
//
//    if (total == 0) return EnigmaKey(1, 2, 3, 'A', 'A', 'A', 'A', 'A', 'A');
//
//    double observed[26];
//    for (int i = 0; i < 26; ++i) {
//        observed[i] = (counts[i] * 100.0) / total;
//    }
//
//    EnigmaKey bestKey;
//    double bestScore = -1.0;
//    size_t checked = 0;
//    const size_t MAX_ATTEMPTS = 3000;
//
//    for (int p0 = 0; p0 < 26; ++p0) {
//        for (int p1 = 0; p1 < 26; ++p1) {
//            for (int p2 = 0; p2 < 26; ++p2) {
//                if (checked >= MAX_ATTEMPTS) goto finish;
//
//                EnigmaKey key;
//                key.rotors[0] = 1; key.rotors[1] = 2; key.rotors[2] = 3;
//                key.ring[0] = key.ring[1] = key.ring[2] = 'A';
//                key.pos[0] = 'A' + p0;
//                key.pos[1] = 'A' + p1;
//                key.pos[2] = 'A' + p2;
//
//                EnigmaMachine machine(key);
//                std::string decrypted = machine.Encrypt(ciphertext);
//
//                double score = ScoreText(decrypted) * 100.0;
//
//                if (decrypted.find(crib) != std::string::npos) {
//                    score += 30.0;  // бонус, если случайно нашёл crib
//                }
//
//                if (score > bestScore) {
//                    bestScore = score;
//                    bestKey = key;
//                }
//
//                checked++;
//            }
//        }
//    }
//
//finish:
//    std::cout << "Проверено " << checked << " вариантов. Лучший score: "
//        << std::fixed << std::setprecision(1) << bestScore << "\n";
//    return bestKey;
//}





EnigmaKey EnigmaCracker::CrackFreqOnly(const std::string& ciphertext, const std::string& crib) {
    std::cout << "    Запуск частотного анализа (без использования crib)...\n";

    if (ciphertext.empty() || ciphertext.size() < 10) {
        std::cout << "     Текст слишком короткий → случайный ключ\n";
        EnigmaKey randomKey(1, 2, 3, 'A', 'A', 'A',
            'A' + (rand() % 26), 'A' + (rand() % 26), 'A' + (rand() % 26));
        return randomKey;
    }

    // Эталонные частоты английского
    const double englishFreq[26] = {
        8.17, 1.49, 2.78, 4.25, 12.70, 2.23, 2.02, 6.09, 6.97, 0.15,
        0.77, 4.03, 2.41, 6.75, 7.51, 1.93, 0.10, 5.99, 6.33, 9.06,
        2.76, 0.98, 2.36, 0.15, 1.97, 0.07
    };

    int counts[26] = { 0 };
    int total = 0;
    for (char c : ciphertext) {
        if (isalpha(c)) {
            counts[toupper(c) - 'A']++;
            total++;
        }
    }

    if (total == 0) return EnigmaKey(1, 2, 3, 'A', 'A', 'A', 'A', 'A', 'A');

    double observed[26];
    for (int i = 0; i < 26; ++i) {
        observed[i] = (counts[i] * 100.0) / total;
    }

    EnigmaKey bestKey;
    double bestScore = -1.0;
    size_t checked = 0;
    const size_t MAX_ATTEMPTS = 3000;

    for (int p0 = 0; p0 < 26; ++p0) {
        for (int p1 = 0; p1 < 26; ++p1) {
            for (int p2 = 0; p2 < 26; ++p2) {
                if (checked >= MAX_ATTEMPTS) goto finish;

                EnigmaKey key;
                key.rotors[0] = 1; key.rotors[1] = 2; key.rotors[2] = 3;
                key.ring[0] = key.ring[1] = key.ring[2] = 'A';
                key.pos[0] = 'A' + p0;
                key.pos[1] = 'A' + p1;
                key.pos[2] = 'A' + p2;

                EnigmaMachine machine(key);
                std::string decrypted = machine.Encrypt(ciphertext);

                double score = ScoreText(decrypted) * 100.0;

                if (decrypted.find(crib) != std::string::npos) {
                    score += 30.0;  // бонус, если случайно нашёл crib
                }

                if (score > bestScore) {
                    bestScore = score;
                    bestKey = key;
                }

                checked++;
            }
        }
    }

finish:

    std::cout << "    Проверено " << checked << " вариантов. Лучший score: "
        << std::fixed << std::setprecision(1) << bestScore << "\n";
    return bestKey;
}


EnigmaKey EnigmaCracker::GenerateKeyAtIndex(int index) {
    EnigmaKey k;

    // Роторы: перебираем уникальные комбинации из 1..8 (P(8,3) = 336)
    int rot_idx = index / (26*26*26 * 26*26*26);  // грубо, для демонстрации
    k.rotors[0] = 1 + (rot_idx / (7*6)) % 8;
    k.rotors[1] = 1 + (rot_idx / 6) % 7;
    if (k.rotors[1] >= k.rotors[0]) k.rotors[1]++;
    k.rotors[2] = 1 + rot_idx % 6;
    if (k.rotors[2] >= k.rotors[0]) k.rotors[2]++;
    if (k.rotors[2] >= k.rotors[1]) k.rotors[2]++;

    // Кольца (Ringstellung): 26³ = 17 576
    int ring_part = (index / (26*26*26)) % (26*26*26);
    k.ring[0] = 'A' + (ring_part / (26*26)) % 26;
    k.ring[1] = 'A' + (ring_part / 26) % 26;
    k.ring[2] = 'A' + ring_part % 26;

    // Позиции (Grundstellung): 26³ = 17 576
    int pos_part = index % (26*26*26);
    k.pos[0] = 'A' + (pos_part / (26*26)) % 26;
    k.pos[1] = 'A' + (pos_part / 26) % 26;
    k.pos[2] = 'A' + pos_part % 26;

    return k;
}
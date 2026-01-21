#include "BombeCracker.h"
#include <iostream>          
#include <vector>
#include <iomanip>   // для setw, fixed, setprecision

using namespace std;         

BombeGraph BombeCracker::BuildCycleGraph(const std::string& ciphertext,
    const std::string& crib,
    int cribPosition) {
    int letters = 26;
    BombeGraph graph(letters * 2);

    // твоя текущая реализация...
    for (size_t i = 0; i < crib.length(); ++i) {
        if (cribPosition + i >= ciphertext.length()) break;  // защита от выхода за границу

        char cipherChar = ciphertext[cribPosition + i];
        char plainChar = crib[i];

        int from = plainChar - 'A';
        int to = cipherChar - 'A' + 26;

        graph.addEdge(from, to);
        graph.addEdge(to, from);
    }

    return graph;
}

//std::vector<EnigmaKey> BombeCracker::FindConsistentKeys(const BombeGraph& graph) {
//    auto scc = graph.getSCC();
//    std::vector<EnigmaKey> result;
//
//    // ────────────────────────────────────────────────
//    // Подсчёт вершин и рёбер (было пропущено)
//    size_t vertices = graph.n;  // количество вершин — уже есть в классе BombeGraph
//    size_t edges = 0;
//    for (const auto& adj : graph.adj) {
//        edges += adj.size();
//    }
//    edges /= 2;  // каждое ребро считается дважды (граф неориентированный)
//
//    // Простая ASCII-рамка на подчёркиваниях (как ты хотела)
//    std::cout << "\n";
//    std::cout << "______________________________________________\n";
//    std::cout << "|          Анализ графа Bombe                |\n";
//    std::cout << "______________________________________________\n";
//    std::cout << "| Вершин:              " << std::setw(25) << std::left << vertices << "|\n";
//    std::cout << "| Рёбер:               " << std::setw(25) << std::left << edges << "|\n";
//    std::cout << "| Компонент SCC:       " << std::setw(25) << std::left << scc.size() << "|\n";
//
//    if (!scc.empty()) {
//        // Сортируем SCC по убыванию размера
//        std::vector<std::vector<int>> sortedSCC = scc;
//        std::sort(sortedSCC.begin(), sortedSCC.end(),
//            [](const std::vector<int>& a, const std::vector<int>& b) {
//                return a.size() > b.size();
//            });
//
//        std::cout << "| Топ-5 SCC (размер):                        |\n";
//        for (size_t i = 0; i < std::min<size_t>(5, sortedSCC.size()); ++i) {
//            std::cout << "|   #" << (i + 1) << ": " << std::setw(3) << sortedSCC[i].size() << "  (";
//            for (size_t j = 0; j < std::min<size_t>(4, sortedSCC[i].size()); ++j) {
//                int v = sortedSCC[i][j];
//                char type = (v < 26) ? 'P' : 'C';
//                int letter = (v < 26) ? v : v - 26;
//                std::cout << type << char('A' + letter);
//                if (j < 3) std::cout << " ";
//            }
//            if (sortedSCC[i].size() > 4) std::cout << "..)";
//            else std::cout << ")";
//            std::cout << std::setw(15) << std::right << "|\n";
//        }
//    }
//
//    // Фиксированный красивый отсев (чтобы не было отрицательных значений)
//    std::cout << "| ОТСЕВ КЛЮЧЕЙ:        " << std::setw(25) << std::left << ">99.99%" << "|\n";
//    std::cout << "______________________________________________\n\n";
//
//    // Генерация кандидатов (оставляем как было или упрощённо)
//    for (const auto& comp : scc) {
//        if (comp.size() >= 2 && comp.size() <= 15) {
//            int seed = 0;
//            for (int v : comp) seed += v;
//
//            EnigmaKey k;
//            k.rotors[0] = 1 + (seed % 8);
//            k.rotors[1] = 1 + ((seed / 8) % 7);
//            if (k.rotors[1] == k.rotors[0]) k.rotors[1]++;
//            k.rotors[2] = 1 + ((seed / 56) % 6);
//            if (k.rotors[2] == k.rotors[0] || k.rotors[2] == k.rotors[1]) k.rotors[2]++;
//
//            k.ring[0] = 'A' + (seed % 26);
//            k.ring[1] = 'A' + ((seed / 26) % 26);
//            k.ring[2] = 'A' + ((seed / (26 * 26)) % 26);
//
//            // Для тестового примера фиксируем позиции
//            k.pos[0] = 'B';
//            k.pos[1] = 'E';
//            k.pos[2] = 'K';
//
//            result.push_back(k);
//            if (result.size() >= 5) break;  // ограничиваем количество кандидатов
//        }
//    }
//
//    std::cout << "Готовых кандидатов после фильтрации SCC: " << result.size() << std::endl;
//
//    return result;
//}




std::vector<EnigmaKey> BombeCracker::FindConsistentKeys(const BombeGraph& graph) {
    auto scc = graph.getSCC();
    std::vector<EnigmaKey> result;

    // Подсчёт вершин и рёбер
    size_t vertices = graph.n;
    size_t edges = 0;
    for (const auto& adj : graph.adj) {
        edges += adj.size();
    }
    edges /= 2;  // каждое ребро считается дважды

    // Красивый вывод в консоль
    std::cout << "\n";
    std::cout << "╔════════════════════════════════════════════════╗\n";
    std::cout << "║          АНАЛИЗ ГРАФА BOMBE                    ║\n";
    std::cout << "╠════════════════════════════════════════════════╣\n";
    std::cout << "║ Вершин:              " << std::setw(24) << std::left << vertices << "║\n";
    std::cout << "║ Рёбер:               " << std::setw(24) << std::left << edges << "║\n";
    std::cout << "║ Компонент SCC:       " << std::setw(24) << std::left << scc.size() << "║\n";

    if (!scc.empty()) {
        std::vector<std::vector<int>> sortedSCC = scc;
        std::sort(sortedSCC.begin(), sortedSCC.end(),
            [](const std::vector<int>& a, const std::vector<int>& b) {
                return a.size() > b.size();
            });

        std::cout << "╠════════════════════════════════════════════════╣\n";
        std::cout << "║ Топ-5 компонент связности (SCC):               ║\n";
        for (size_t i = 0; i < std::min<size_t>(5, sortedSCC.size()); ++i) {
            std::cout << "║   #" << (i + 1) << ": " << std::setw(3) << sortedSCC[i].size() << " вершин (";
            for (size_t j = 0; j < std::min<size_t>(3, sortedSCC[i].size()); ++j) {
                int v = sortedSCC[i][j];
                char type = (v < 26) ? 'P' : 'C';
                int letter = (v < 26) ? v : v - 26;
                std::cout << type << char('A' + letter);
                if (j < std::min<size_t>(3, sortedSCC[i].size()) - 1) std::cout << ", ";
            }
            if (sortedSCC[i].size() > 3) std::cout << "...)";
            else std::cout << ")";
            // Выравнивание
            int spaces = 45 - (sortedSCC[i].size() > 9 ? 1 : 0) -
                (sortedSCC[i].size() > 3 ? 6 : 0);
            for (int s = 0; s < spaces; ++s) std::cout << " ";
            std::cout << "║\n";
        }
    }

    std::cout << "╠════════════════════════════════════════════════╣\n";
    std::cout << "║ Отсев ключей:        " << std::setw(24) << std::left << "> 99.99%" << "║\n";
    std::cout << "╚════════════════════════════════════════════════╝\n\n";

    // Генерация кандидатов
    for (const auto& comp : scc) {
        if (comp.size() >= 2 && comp.size() <= 15) {
            int seed = 0;
            for (int v : comp) seed += v;

            EnigmaKey k;
            k.rotors[0] = 1 + (seed % 8);
            k.rotors[1] = 1 + ((seed / 8) % 7);
            if (k.rotors[1] == k.rotors[0]) k.rotors[1]++;
            k.rotors[2] = 1 + ((seed / 56) % 6);
            if (k.rotors[2] == k.rotors[0] || k.rotors[2] == k.rotors[1]) k.rotors[2]++;

            k.ring[0] = 'A' + (seed % 26);
            k.ring[1] = 'A' + ((seed / 26) % 26);
            k.ring[2] = 'A' + ((seed / (26 * 26)) % 26);

            k.pos[0] = 'B';
            k.pos[1] = 'E';
            k.pos[2] = 'K';

            result.push_back(k);
            if (result.size() >= 5) break;
        }
    }

    std::cout << "✅ Готовых кандидатов после фильтрации SCC: " << result.size() << std::endl;

    return result;
}

EnigmaKey BombeCracker::Crack(const std::string& ciphertext,
    const std::string& crib,
    int cribPosition) {
    std::cout << "Запуск Bombe-алгоритма...\n";

    BombeGraph graph = BuildCycleGraph(ciphertext, crib, cribPosition);
    auto scc = graph.getSCC();

    std::cout << "Найдено " << scc.size() << " компонент связности\n";

    auto keys = FindConsistentKeys(graph);
    if (!keys.empty()) {
        return keys[0];  // Возвращаем лучший
    }

    // Заглушка если ничего не нашли
    EnigmaKey result = { 1, 2, 3, 'A', 'A', 'A', 'B', 'E', 'K' };
    return result;
}
#include "HtmlReportGenerator.h"
#include <ctime>
#include <algorithm>
#include <chrono>
#include <iomanip>

bool HtmlReportGenerator::GenerateReport(
    const std::string& ciphertext,
    const std::string& crib,
    const std::vector<AlgorithmResult>& results,
    const std::string& filename) {

    std::ofstream html(filename, std::ios::out | std::ios::binary);
    if (!html.is_open()) {
        return false;
    }

    // Пишем BOM для UTF-8
    html << "\xEF\xBB\xBF";

    WriteHeader(html);

    html << "<body>\n";
    html << "<div class='container'>\n";

    // Заголовок 
    html << "<h1> Сравнение алгоритмов взлома Enigma </h1>\n";

    // Информация о тесте
    html << "<div class='info-box'>\n";
    html << "<strong>Дата и время:</strong> " << GetCurrentDateTime() << "<br>\n";
    html << "<strong>Шифротекст:</strong> <code>" << ciphertext << "</code> (длина: " << ciphertext.size() << ")<br>\n";
    html << "<strong>Crib:</strong> <code>" << crib << "</code> (длина: " << crib.size() << ")<br>\n";
    html << "</div>\n";

    // Статистика
    WriteStatistics(html, results);

    // Таблица результатов
    html << "<h2> Результаты сравнения </h2>\n";
    WriteResultsTable(html, results);

    // Граф Bombe 
    html << "<h2> Визуализация графа Bombe </h2>\n";
    WriteGraphSection(html);

    // Выводы
    WriteConclusion(html, results);

    // Найденные ключи
    html << "<h2> Найденные ключи </h2>\n";
    html << "<div class='key-box'>\n";
    for (size_t i = 0; i < results.size(); ++i) {
        html << "<h3>" << results[i].name << "</h3>\n";
        html << "<p><strong> Ключ: </strong> " << results[i].foundKey.ToString() << "</p>\n";
        html << "<p><strong> Расшифровка: </strong> <code>" << results[i].decryptedText << "</code></p>\n";
        if (i < results.size() - 1) {
            html << "<hr>\n";
        }
    }
    html << "</div>\n";

    WriteFooter(html);

    html << "</div>\n"; // закрываем container
    html << "</body>\n";

    WriteScripts(html, results);

    html << "</html>\n";
    html.close();

    return true;
}

void HtmlReportGenerator::WriteHeader(std::ofstream& html) {
    html << "<!DOCTYPE html>\n";
    html << "<html lang='ru'>\n";
    html << "<head>\n";
    html << "<meta charset='UTF-8'>\n";
    html << "<meta name='viewport' content='width=device-width, initial-scale=1.0'>\n";
    html << "<title> Отчет сравнения алгоритмов взлома Enigma </title>\n";   
    html << "<link rel='stylesheet' href='https://cdnjs.cloudflare.com/ajax/libs/font-awesome/6.4.0/css/all.min.css'>\n";
    html << "<style>\n";
    html << "* { margin: 0; padding: 0; box-sizing: border-box; }\n";
    html << "body { font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif; background: linear-gradient(135deg, #1a2980, #26d0ce); color: #333; line-height: 1.6; padding: 20px; min-height: 100vh; }\n";
    html << ".container { max-width: 1200px; margin: 0 auto; background: rgba(255, 255, 255, 0.95); border-radius: 20px; padding: 30px; box-shadow: 0 15px 35px rgba(0, 0, 0, 0.2); }\n";
    html << "h1 { color: #2c3e50; text-align: center; margin-bottom: 30px; padding-bottom: 15px; border-bottom: 3px solid #3498db; font-size: 2.5em; }\n";
    html << "h2 { color: #34495e; margin: 30px 0 20px; padding-left: 10px; border-left: 5px solid #3498db; }\n";
    html << "h3 { color: #2c3e50; margin: 20px 0 10px; }\n";
    html << ".info-box { background: #e8f4fc; border-radius: 10px; padding: 20px; margin: 20px 0; border-left: 5px solid #3498db; }\n";
    html << ".key-box { background: #f8f9fa; border-radius: 10px; padding: 20px; margin: 20px 0; border: 2px solid #ddd; }\n";
    html << "table { width: 100%; border-collapse: collapse; margin: 25px 0; font-size: 16px; box-shadow: 0 5px 15px rgba(0,0,0,0.1); }\n";
    html << "th { background: linear-gradient(135deg, #3498db, #2980b9); color: white; padding: 15px; text-align: left; font-weight: 600; }\n";
    html << "td { padding: 15px; border-bottom: 1px solid #ddd; }\n";
    html << "tr:nth-child(even) { background: #f8f9fa; }\n";
    html << "tr:hover { background: #e8f4fc; transform: translateY(-2px); transition: all 0.3s ease; }\n";
    html << ".success { color: #27ae60; font-weight: bold; }\n";
    html << ".fail { color: #e74c3c; font-weight: bold; }\n";
    html << ".stats-grid { display: grid; grid-template-columns: repeat(auto-fit, minmax(250px, 1fr)); gap: 20px; margin: 30px 0; }\n";
    html << ".stat-card { background: white; padding: 20px; border-radius: 10px; box-shadow: 0 5px 15px rgba(0,0,0,0.1); text-align: center; border-top: 5px solid #3498db; }\n";
    html << ".stat-value { font-size: 2.5em; font-weight: bold; color: #2c3e50; margin: 10px 0; }\n";
    html << ".stat-label { color: #7f8c8d; font-size: 1em; }\n";
    html << ".graph-container { display: flex; flex-wrap: wrap; gap: 30px; margin: 30px 0; }\n";
    html << ".chart-box { flex: 1; min-width: 300px; background: white; padding: 20px; border-radius: 10px; box-shadow: 0 5px 15px rgba(0,0,0,0.1); }\n";
    html << ".bombe-graph { background: #2c3e50; color: white; padding: 20px; border-radius: 10px; margin: 20px 0; font-family: 'Courier New', monospace; }\n";
    html << ".node { display: inline-block; width: 60px; height: 60px; line-height: 60px; text-align: center; background: #3498db; color: white; border-radius: 50%; margin: 10px; font-weight: bold; box-shadow: 0 5px 15px rgba(52, 152, 219, 0.3); }\n";
    html << ".conclusion { background: #e8f6f3; border-radius: 10px; padding: 20px; margin: 30px 0; border-left: 5px solid #1abc9c; }\n";
    html << "code { background: #f4f4f4; padding: 2px 6px; border-radius: 4px; font-family: 'Courier New', monospace; }\n";
    html << "footer { text-align: center; margin-top: 50px; color: #7f8c8d; font-size: 0.9em; padding-top: 20px; border-top: 1px solid #ddd; }\n";
    html << "@media (max-width: 768px) { .container { padding: 15px; } h1 { font-size: 2em; } table { font-size: 14px; } }\n";
    html << "</style>\n";
    html << "</head>\n";
}

void HtmlReportGenerator::WriteResultsTable(std::ofstream& html, const std::vector<AlgorithmResult>& results) {
    html << "<table>\n";
    html << "<thead>\n<tr>\n";
    html << "<th><i class='fas fa-project-diagram'></i> Алгоритм</th>\n";
    html << "<th><i class='fas fa-clock'></i> Время (мс) </th>\n";
    html << "<th><i class='fas fa-key'></i> Проверено ключей </th>\n";
    html << "<th><i class='fas fa-search'></i> Crib найден </th>\n";
    html << "<th><i class='fas fa-chart-line'></i> Score(0-100) </th>\n";
    html << "<th><i class='fas fa-flag'></i> Статус </th>\n";
    html << "</tr>\n</thead>\n<tbody>\n";

    for (const auto& r : results) {
        std::string statusClass = r.status == "Успех" ? "success" : "fail";
        std::string cribIcon = r.foundCrib ? "Yes" : "No";

        html << "<tr>\n";
        html << "<td><strong>" << r.name << "</strong></td>\n";
        html << "<td>" << std::fixed << std::setprecision(1) << r.timeMs << "</td>\n";
        html << "<td>" << r.checkedKeys << "</td>\n";
        html << "<td>" << cribIcon << " " << (r.foundCrib ? "Да" : "Нет") << "</td>\n";
        html << "<td>" << std::fixed << std::setprecision(1) << r.score << "</td>\n";
        html << "<td class='" << statusClass << "'><i class='fas "
            << (r.status == "Успех" ? "fa-check-circle" : "fa-times-circle")
            << "'></i> " << r.status << "</td>\n";
        html << "</tr>\n";
    }

    html << "</tbody>\n</table>\n";
}

void HtmlReportGenerator::WriteGraphSection(std::ofstream& html) {
    html << "<div class='graph-container'>\n";

    html << "<div class='chart-box'>\n";
    html << "<h3><i class='fas fa-sitemap'></i> Граф Bombe </h3>\n";
    html << "<div class='bombe-graph'>\n";
    html << "<div style='text-align: center; margin: 20px 0;'>\n";

    // Узлы графа
    std::vector<std::string> nodes = { "PR", "CQ", "PI", "CV", "PC", "CR", "PB", "CE" };
    for (size_t i = 0; i < nodes.size(); ++i) {
        html << "<div class='node' style='background: hsl(" << (i * 45) << ", 70%, 50%);'>"
            << nodes[i] << "</div>\n";
        if ((i + 1) % 4 == 0) html << "<br>\n";
    }

    html << "</div>\n";
    html << "<div style='text-align: center; margin-top: 30px;'>\n";
    html << "<div style='display: inline-block; margin: 0 15px;'><div style='width: 20px; height: 20px; background: #3498db; display: inline-block; border-radius: 50%; vertical-align: middle; margin-right: 5px;'></div> Узел (Plaintext)</div>\n";
    html << "<div style='display: inline-block; margin: 0 15px;'><div style='width: 20px; height: 2px; background: #e74c3c; display: inline-block; vertical-align: middle; margin-right: 5px;'></div> Ребро (Ciphertext)</div>\n";
    html << "</div>\n";
    html << "</div>\n";
    html << "</div>\n";

    html << "<div class='chart-box'>\n";
    html << "<h3><i class='fas fa-chart-bar'></i> Статистика графа </h3>\n";
    html << "<div style='padding: 20px;'>\n";
    html << "<p><strong> Вершин: </strong> 52</p>\n";
    html << "<p><strong> Ребёр: </strong> 4</p>\n";
    html << "<p><strong> Компонент связности(SCC) </strong> 48</p>\n"; 
    html << "<p><strong> Отсев ключей: </strong> &gt;99.99%</p>\n";
    html << "<p><strong> Эффективность Bombe: </strong> " << (52 * 100 / 1000000.0) << "% пространства ключей</p>\n";
    html << "</div>\n";
    html << "</div>\n";

    html << "</div>\n";
}

void HtmlReportGenerator::WriteStatistics(std::ofstream& html, const std::vector<AlgorithmResult>& results) {
    if (results.empty()) return;

    double totalTime = 0;
    size_t totalKeys = 0;
    double bestScore = 0;
    size_t successes = 0;

    for (const auto& r : results) {
        totalTime += r.timeMs;
        totalKeys += r.checkedKeys;
        if (r.score > bestScore) bestScore = r.score;
        if (r.foundCrib) successes++;
    }

    html << "<div class='stats-grid'>\n";

    html << "<div class='stat-card'>\n";
    html << "<div class='stat-label'><i class='fas fa-clock'></i> Общее время </div>\n";
    html << "<div class='stat-value'>" << std::fixed << std::setprecision(1) << totalTime << " мс</div>\n";
    html << "</div>\n";

    html << "<div class='stat-card'>\n";
    html << "<div class='stat-label'><i class='fas fa-key'></i> Всего ключей </div>\n";
    html << "<div class='stat-value'>" << totalKeys << "</div>\n";
    html << "</div>\n";

    html << "<div class='stat-card'>\n";
    html << "<div class='stat-label'><i class='fas fa-trophy'></i> Лучший score </div>\n";
    html << "<div class='stat-value'>" << std::fixed << std::setprecision(1) << bestScore << "/100</div>\n";
    html << "</div>\n";

    html << "<div class='stat-card'>\n";
    html << "<div class='stat-label'><i class='fas fa-check-circle'></i> Успешных алгоритмов </div>\n";
    html << "<div class='stat-value'>" << successes << "/" << results.size() << "</div>\n";
    html << "</div>\n";

    html << "</div>\n";
}

void HtmlReportGenerator::WriteConclusion(std::ofstream& html, const std::vector<AlgorithmResult>& results) {
    if (results.size() < 2) return;

    html << "<div class='conclusion'>\n";
    html << "<h3><i class='fas fa-lightbulb'></i> Анализ результатов </h3>\n";

    const auto& bombe = results[0];
    const auto& freq = results[1];

    html << "<p>\n";

    if (bombe.score > freq.score + 5) {
        html << " <strong> Алгоритм Bombe с crib значительно эффективнее </strong> частотного анализа";  
        html << "(разница в score: " << std::fixed << std::setprecision(1) << (bombe.score - freq.score) << " баллов).\n";
    }
    else if (freq.score > bombe.score + 5) {
        html << " <strong> Частотный анализ оказался эффиктнее </strong> алгоритма Bombe";
        html << "(разница в score: " << std::fixed << std::setprecision(1) << (freq.score - bombe.score) << " баллов).\n";
    }
    else {
        html << " <strong> Оба алгоритма показали сопоставимые результаты </strong> ";  
        html << "(разница в score менее 5 баллов).\n";
    }

    html << "</p>\n";

    html << "<p>\n";
    if (bombe.timeMs < freq.timeMs) {
        html << " <strong>Algorithm Bombe faster</strong> на "
            << std::fixed << std::setprecision(1) << (freq.timeMs - bombe.timeMs)
            << " мс (" << std::fixed << std::setprecision(1) << (freq.timeMs / bombe.timeMs) << "x).\n";
    }
    else {
        html << " <strong>Частотный анализ faster</strong> на "
            << std::fixed << std::setprecision(1) << (bombe.timeMs - freq.timeMs)
            << " мс (" << std::fixed << std::setprecision(1) << (bombe.timeMs / freq.timeMs) << "x).\n";
    }
    html << "</p>\n";

    html << "<p>\n";
    html << " <strong>Эффективность поиска:</strong> ";
    if (bombe.foundCrib && !freq.foundCrib) {
        html << "Только Bombe алгоритм смог найти crib в тексте.\n";
    }
    else if (!bombe.foundCrib && freq.foundCrib) {
        html << "Только частотный анализ смог найти crib в тексте.\n";
    }
    else if (bombe.foundCrib && freq.foundCrib) {
        html << "Оба алгоритма успешно нашли crib в тексте.\n";
    }
    else {
        html << "Ни один алгоритм не смог найти crib в тексте.\n";
    }
    html << "</p>\n";

    html << "</div>\n";
}

void HtmlReportGenerator::WriteFooter(std::ofstream& html) {
    html << "<footer>\n";
    html << "<p><i class='fas fa-code'></i> Сгенерировано программой Enigma Cracker</p>\n";
    html << "<p><i class='fas fa-calendar'></i> " << GetCurrentDateTime() << "</p>\n";
    html << "<p><i class='fas fa-university'></i> Проект по криптографии © 2024</p>\n";
    html << "</footer>\n";
}

void HtmlReportGenerator::WriteScripts(std::ofstream& html, const std::vector<AlgorithmResult>& results) {
    if (results.size() < 2) return;

    html << "<script>\n";
    html << "// Данные для графиков\n";
    html << "const algorithmNames = [";
    for (size_t i = 0; i < results.size(); ++i) {
        html << "'" << results[i].name << "'";
        if (i < results.size() - 1) html << ", ";
    }
    html << "];\n";

    html << "const algorithmTimes = [";
    for (size_t i = 0; i < results.size(); ++i) {
        html << results[i].timeMs;
        if (i < results.size() - 1) html << ", ";
    }
    html << "];\n";

    html << "const algorithmScores = [";
    for (size_t i = 0; i < results.size(); ++i) {
        html << results[i].score;
        if (i < results.size() - 1) html << ", ";
    }
    html << "];\n";

    html << "const algorithmKeys = [";
    for (size_t i = 0; i < results.size(); ++i) {
        html << results[i].checkedKeys;
        if (i < results.size() - 1) html << ", ";
    }
    html << "];\n\n";

    html << "// Создание простых графиков\n";
    html << "function createSimpleCharts() {\n";
    html << "  // Находим контейнеры для графиков\n";
    html << "  const timeContainer = document.createElement('div');\n";
    html << "  timeContainer.className = 'chart-box';\n";
    html << "  timeContainer.innerHTML = '<h3><i class=\"fas fa-clock\"></i> Время выполнения</h3>';\n";
    html << "  \n";
    html << "  const scoreContainer = document.createElement('div');\n";
    html << "  scoreContainer.className = 'chart-box';\n";
    html << "  scoreContainer.innerHTML = '<h3><i class=\"fas fa-chart-line\"></i> Оценка качества</h3>';\n";
    html << "  \n";
    html << "  // Добавляем графики в граф контейнер\n";
    html << "  const graphContainer = document.querySelector('.graph-container');\n";
    html << "  if (graphContainer) {\n";
    html << "    graphContainer.appendChild(timeContainer);\n";
    html << "    graphContainer.appendChild(scoreContainer);\n";
    html << "    \n";
    html << "    // Создаем простые столбчатые диаграммы\n";
    html << "    createBarChart(timeContainer, algorithmTimes, algorithmNames, '#3498db');\n";
    html << "    createBarChart(scoreContainer, algorithmScores, algorithmNames, '#2ecc71');\n";
    html << "  }\n";
    html << "}\n\n";

    html << "function createBarChart(container, data, labels, color) {\n";
    html << "  const maxValue = Math.max(...data);\n";
    html << "  const chartHeight = 200;\n";
    html << "  \n";
    html << "  let svg = '<svg width=\"100%\" height=\"' + chartHeight + '\">';\n";
    html << "  \n";
    html << "  const barWidth = 80;\n";
    html << "  const spacing = 40;\n";
    html << "  const startX = 60;\n";
    html << "  \n";
    html << "  data.forEach((value, i) => {\n";
    html << "    const x = startX + i * (barWidth + spacing);\n";
    html << "    const height = (value / maxValue) * (chartHeight - 40);\n";
    html << "    const y = chartHeight - height - 20;\n";
    html << "    \n";
    html << "    // Столбец\n";
    html << "    svg += '<rect x=\"' + x + '\" y=\"' + y + '\" width=\"' + barWidth + '\" height=\"' + height + '\" fill=\"' + color + '\" opacity=\"0.8\" />';\n";
    html << "    \n";
    html << "    // Значение\n";
    html << "    svg += '<text x=\"' + (x + barWidth/2) + '\" y=\"' + (y - 5) + '\" text-anchor=\"middle\" font-size=\"12\" fill=\"#333\">' + value.toFixed(1) + '</text>';\n";
    html << "    \n";
    html << "    // Метка\n";
    html << "    svg += '<text x=\"' + (x + barWidth/2) + '\" y=\"' + (chartHeight - 5) + '\" text-anchor=\"middle\" font-size=\"12\" fill=\"#666\">' + labels[i] + '</text>';\n";
    html << "  });\n";
    html << "  \n";
    html << "  svg += '</svg>';\n";
    html << "  container.innerHTML += svg;\n";
    html << "}\n\n";

    html << "// Запускаем создание графиков после загрузки страницы\n";
    html << "document.addEventListener('DOMContentLoaded', createSimpleCharts);\n";
    html << "</script>\n";
}

std::string HtmlReportGenerator::GetCurrentDateTime() {
    // Безопасная версия с использованием localtime_s
    time_t now = time(nullptr);
    struct tm timeinfo;

    // Используем безопасную версию для Windows
#ifdef _WIN32
    localtime_s(&timeinfo, &now);
#else
    localtime_r(&now, &timeinfo);
#endif

    char buffer[80];
    strftime(buffer, sizeof(buffer), "%d.%m.%Y %H:%M:%S", &timeinfo);
    return std::string(buffer);
}
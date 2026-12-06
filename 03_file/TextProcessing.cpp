#include "TextProcessing.h"

#include <cctype>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

void printSentences(const std::filesystem::path& path, std::ostream& output) {
    std::ifstream file(path);
    if (!file) {
        throw std::runtime_error("Не удалось открыть текстовый файл.");
    }
    std::ostringstream text;
    char symbol;
    while (file.get(symbol)) {
        text.put(symbol);
    }
    if (file.bad()) {
        throw std::runtime_error("Ошибка чтения текстового файла.");
    }

    std::string content = text.str();
    if (content.compare(0, 3, "\xEF\xBB\xBF") == 0) {
        content.erase(0, 3);
    }
    std::istringstream input(content);
    std::ostringstream questions;
    std::ostringstream exclamations;
    std::string sentence;

    while (input.get(symbol)) {
        if (std::isspace(static_cast<unsigned char>(symbol))) {
            if (!sentence.empty() && sentence.back() != ' ') {
                sentence += ' ';
            }
            continue;
        }
        sentence += symbol;
        if (symbol != '.' && symbol != '?' && symbol != '!') {
            continue;
        }

        const bool hasText = sentence.size() > 1;
        const char ending = symbol;
        while (input.peek() == '.' || input.peek() == '?' || input.peek() == '!') {
            sentence += static_cast<char>(input.get());
        }
        if (hasText && ending == '?') {
            questions << sentence << '\n';
        } else if (hasText && ending == '!') {
            exclamations << sentence << '\n';
        }
        sentence.clear();
    }

    const std::string questionText = questions.str();
    const std::string exclamationText = exclamations.str();
    if (questionText.empty() && exclamationText.empty()) {
        output << "Вопросительные и восклицательные предложения не найдены.\n";
    } else {
        output << questionText << exclamationText;
    }
}

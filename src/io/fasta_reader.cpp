#include "fasta_reader.hpp"

#include <algorithm>
#include <cctype>
#include <string>
#include <string_view>

namespace GenomeScope::IO {
    namespace {
        constexpr std::string_view ValidDnaSymbols = "ACGTRYSWKMBDHVN";

        bool IsBlank(const std::string& line) {
            for (const auto& c : line) {
                if (!std::isspace(static_cast<unsigned char>(c))) {
                    return false;
                }
            }
            return true;
        }

        std::string Trim(const std::string& line) {
            auto it1 = std::find_if_not(line.begin(), line.end(), [](unsigned char ch) {return std::isspace(ch);});
            auto it2 = std::find_if(it1, line.end(), [](unsigned char ch) {return std::isspace(ch);});
            return std::string(it1, it2);
        }

        bool IsValidDnaSymbol(char symbol) {
            return ValidDnaSymbols.find(symbol) != ValidDnaSymbols.end();
        }
    }

    std::optional<FastaRecord> FastaReader::Next() {
        std::string line;
        while (std::getline(Input, line)) {
            if (IsBlank(line)) {
                continue;
            }

            line = Trim(line);

            if (line.size() > 0 && line[0] == '>') {
                auto Next = Current;
                Current.Header = line.erase(0, 1);
                if (Current.Header.empty()) {
                    throw FastaParseError("Empty FASTA header");
                }
                Current.Sequence.clear();
                if (!Next.Header.empty()) {
                    if (Next.Sequence.empty()) {
                        throw FastaParseError("Empty DNA sequence");
                    }
                    return Next;
                }
            } else {
                if (Current.Header.empty()) {
                    throw FastaParseError("Empty FASTA header");
                }
                for (auto& c : line) {
                    c = std::toupper(static_cast<unsigned char>(c));

                    if (!IsValidDnaSymbol(c)) {
                        throw FastaParseError("Invalid DNA sequence");
                    }
                }

                Current.Sequence += line;
            }
        }

        if (Current.Header.empty()) {
            return std::nullopt;
        }

        if (Current.Sequence.empty()) {
            throw FastaParseError("Empty DNA sequence");
        }

        auto Next = Current;
        Current.Header.clear();
        Current.Sequence.clear();
        return Next;
    }
}
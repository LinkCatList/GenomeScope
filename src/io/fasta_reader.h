#include <istream>
#include <optional>
#include <stdexcept>
#include <string>

namespace GenomeScope::IO {
    struct FastaRecord {
        std::string Header;
        std::string Sequence;
    };

    class FastaParseError : public std::runtime_error {
        public:
            FastaParseError(const std::string& message)
                : std::runtime_error(message) {}
    };

    class FastaReader {
        public:
            FastaReader(std::istream& input)
                : Input(input) {}

            std::optional<FastaRecord> Next();

        private:
            std::istream& Input;
            FastaRecord Current;
    };
}

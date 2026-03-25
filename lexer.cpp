
#include "lexer.h"
#include <cctype>

// TR: Bu yapıcı metot, lexer nesnesini verilen giriş metniyle başlatır, başlangıç konumunu ayarlar ve ilk karakteri yükler.
// EN: This constructor initializes the lexer with the given input text, sets the starting position, and loads the first character.
Lexer::Lexer(const std::string& input)
    : text(input), pos(0)
{
    currentChar = text[pos];
}

// TR: Bu metot, mevcut karakter konumunu bir sonraki karaktere ilerletir ve giriş sonuna ulaşıldığında boş karakter atar.
// EN: This method moves the current character position to the next character and assigns a null character when the end of input is reached.
void Lexer::advance() {
    pos++;
    if (pos < text.length())
        currentChar = text[pos];
    else
        currentChar = '\0';
}

// TR: Bu metot, ardışık boşluk karakterlerini atlayarak anlamlı karaktere ulaşır.
// EN: This method skips consecutive whitespace characters until it reaches a meaningful character.
void Lexer::skipWhitespace() {
    while (currentChar != '\0' && std::isspace(currentChar))
        advance();
}

// TR: Bu metot, harf ve rakamlardan oluşan bir tanımlayıcıyı okur; eğer sonuç ayrılmış bir kelimeyse anahtar kelime olarak döndürür.
// EN: This method reads an identifier made of letters and digits; if the result is a reserved word, it returns it as a keyword.
Token Lexer::identifier() {
    std::string result;

    while (currentChar != '\0' && std::isalnum(currentChar)) {
        result += currentChar;
        advance();
    }

    if (result == "tamsayi" ||
        result == "yazi" ||
        result == "eger" ||
        result == "degilse" ||
        result == "iken" ||
        result == "icin" ||
        result == "yaz" ||
        result == "tur" ||
        result == "boyut")
    {
        return { TokenType::KEYWORD, result };
    }

    return { TokenType::IDENTIFIER, result };
}

// TR: Bu metot, rakamlardan oluşan bir sayıyı okur ve sayı tokenı olarak döndürür.
// EN: This method reads a number made of digits and returns it as a number token.
Token Lexer::number() {
    std::string result;

    while (currentChar != '\0' && std::isdigit(currentChar)) {
        result += currentChar;
        advance();
    }

    return { TokenType::NUMBER, result };
}

// TR: Bu metot, giriş metnini baştan sona tarar ve tüm parçaları uygun tokenlara dönüştürerek bir liste halinde döndürür.
// EN: This method scans the input text from start to finish and converts all parts into the appropriate tokens, returning them as a list.
std::vector<Token> Lexer::tokenize() {
    std::vector<Token> tokens;

    while (currentChar != '\0') {

        if (std::isspace(currentChar)) {
            skipWhitespace();
            continue;
        }

        if (std::isalpha(currentChar))
            tokens.push_back(identifier());

        else if (std::isdigit(currentChar))
            tokens.push_back(number());

        else if (currentChar == ';') {
            tokens.push_back({ TokenType::SEMICOLON, ";" });
            advance();
        }

        else if (currentChar == '{') {
            tokens.push_back({ TokenType::LEFT_BRACE, "{" });
            advance();
        }

        else if (currentChar == '}') {
            tokens.push_back({ TokenType::RIGHT_BRACE, "}" });
            advance();
        }

        else if (currentChar == '(') {
            tokens.push_back({ TokenType::LEFT_PAREN, "(" });
            advance();
        }

        else if (currentChar == ')') {
            tokens.push_back({ TokenType::RIGHT_PAREN, ")" });
            advance();
        }

        else if (currentChar == '"')
        {
            tokens.push_back(string());
        }
        // Operators من حرفين
        else if (currentChar == '=' && text[pos + 1] == '=')
        {
            tokens.push_back({ TokenType::OPERATOR, "==" });
            advance();
            advance();
        }
        else if (currentChar == '!' && text[pos + 1] == '=')
        {
            tokens.push_back({ TokenType::OPERATOR, "!=" });
            advance();
            advance();
        }
        else if (currentChar == '>' && text[pos + 1] == '=')
        {
            tokens.push_back({ TokenType::OPERATOR, ">=" });
            advance();
            advance();
        }
        else if (currentChar == '<' && text[pos + 1] == '=')
        {
            tokens.push_back({ TokenType::OPERATOR, "<=" });
            advance();
            advance();
        }
        else if (currentChar == '>' || currentChar == '<' || currentChar == '=')
        {
            tokens.push_back({ TokenType::OPERATOR, std::string(1, currentChar) });
            advance();
        }
        else if (currentChar == ',')
        {
            tokens.push_back({ TokenType::OPERATOR, "," });
            advance();
        }

        else {
            tokens.push_back({ TokenType::UNKNOWN, std::string(1, currentChar) });
            advance();
        }
    }

    tokens.push_back({ TokenType::END_OF_FILE, "" });

    return tokens;
}


// TR: Bu metot, çift tırnak içindeki metni okur ve string tokenı olarak döndürür.
// EN: This method reads the text inside double quotes and returns it as a string token.
Token Lexer::string()
{
    std::string result;
    advance(); // تجاوز أول "

    while (currentChar != '"' && currentChar != '\0')
    {
        result += currentChar;
        advance();
    }

    advance(); // تجاوز "

    return { TokenType::STRING, result };
}
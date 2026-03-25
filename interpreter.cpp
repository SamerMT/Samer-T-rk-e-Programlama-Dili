#include "interpreter.h"
#include <sstream>
#include <QInputDialog>
#include<iostream>

// TR: Bu yapıcı metot, yorumlayıcıyı verilen token listesi ile başlatır ve başlangıç pozisyonunu sıfıra ayarlar.
// EN: This constructor initializes the interpreter with the given token list and sets the starting position to zero.

Interpreter::Interpreter(const std::vector<Token>& tokens)
    : tokens(tokens), pos(0)
{
}

// TR: Bu metot, mevcut token pozisyonunu bir sonraki tokene ilerletir.
// EN: This method advances the current token position to the next token.

void Interpreter::advance()
{
    if (pos < tokens.size())
        pos++;
}
// TR: Bu metot, mevcut pozisyondaki tokenı döndürür; eğer token kalmadıysa dosya sonu tokenı döner.
// EN: This method returns the token at the current position; if no tokens remain, it returns an end-of-file token.

Token Interpreter::currentToken()
{
    if (pos < tokens.size())
        return tokens[pos];

    return { TokenType::END_OF_FILE, "" };
}

// TR: Bu metot, tüm tokenları sırayla çalıştırır ve oluşan çıktıyı metin olarak döndürür. Ayrıca sonsuz döngü riskine karşı güvenlik sayacı içerir.
// EN: This method executes all tokens sequentially and returns the produced output as text. It also includes a safety counter to prevent infinite loops.

std::string Interpreter::execute()
{

    std::stringstream output;


    //
    int safetyCounter = 0;

    while (currentToken().type != TokenType::END_OF_FILE)
    {
        executeStatement(output);

        safetyCounter++;
        if (safetyCounter > 10000)
        {
            output << "Runtime Error: Infinite Loop Detected\n";
            break;
        }
    }


    //
   

  /*  while (currentToken().type != TokenType::END_OF_FILE)
    {
        executeStatement(output);
    }*/

    return output.str();
}

// TR: Bu metot, mevcut tokena göre hangi ifadenin çalıştırılacağını belirler ve uygun yardımcı metodu çağırır.
// EN: This method determines which statement should be executed based on the current token and calls the appropriate helper method.

void Interpreter::executeStatement(std::stringstream& output)
{
    if (currentToken().value == "tamsayi" ||
        currentToken().value == "yazi")
        executeVar();
    else if (currentToken().value == "yaz")
        executeYaz(output);
    else if (currentToken().value == "eger")
        executeIf(output);
    else if (currentToken().value == "iken")
        executeWhile(output);
    else if (currentToken().value == "icin")
        executeFor(output);
    else if (currentToken().value == "tur")
        executeTur(output);
    else if (currentToken().value == "boyut")
        executeBoyut(output);
    else if (currentToken().value == "oku")
        executeOku(output);
    else
        advance();
}
//
// TR: Bu metot, yeni bir değişken tanımlar, türünü ve başlangıç değerini belirler, ardından değişkenler tablosuna ekler.
// EN: This method declares a new variable, sets its type and initial value, and then stores it in the variables table.

void Interpreter::executeVar()
{
    std::string type = currentToken().value;
    advance(); // تجاوز نوع المتغير (tamsayi / yazi)

    std::string varName = currentToken().value;
    advance(); // تجاوز اسم المتغير

    advance(); // تجاوز "="

    Variable var;
    var.type = type;

    if (type == "tamsayi")
    {
        int value = evaluateExpression();
        var.intValue = value;
    }
    else if (type == "yazi")
    {
        if (currentToken().type == TokenType::STRING)
        {
            var.stringValue = currentToken().value;
            advance();
        }
    }
    if (variables.find(varName) != variables.end())
    {
        std::cout << "Error: Variable already defined\n";
    }

    variables[varName] = var;

    advance(); // تجاوز ";"
}



// TR: Bu metot, verilen değeri veya değişken içeriğini çıktı akışına yazdırır.
// EN: This method prints the given value or variable content to the output stream.

void Interpreter::executeYaz(std::stringstream& output)
{
    advance(); // تجاوز "yaz"

    if (currentToken().type == TokenType::STRING)
    {
        output << currentToken().value << "\n";
    }
    else if (currentToken().type == TokenType::NUMBER)
    {
        output << currentToken().value << "\n";
    }
    else
    {
        std::string varName = currentToken().value;

        if (variables.find(varName) != variables.end())
        {
            if (variables[varName].type == "tamsayi")
                output << variables[varName].intValue << "\n";
            else if (variables[varName].type == "yazi")
                output << variables[varName].stringValue << "\n";
        }
        else
        {
            output << "Undefined variable\n";
        }
    }

    advance();
    advance();
}


// TR: Bu metot, sayısal bir ifadeyi değerlendirir ve sonucu tam sayı olarak döndürür.
// EN: This method evaluates a numeric expression and returns the result as an integer.

int Interpreter::evaluateExpression()
{
    int left;

    if (currentToken().type == TokenType::NUMBER)
        left = std::stoi(currentToken().value);
    else
        left = variables[currentToken().value].intValue;

    advance();

    if (currentToken().value == "+" ||
        currentToken().value == "-" ||
        currentToken().value == "*" ||
        currentToken().value == "/")
    {
        std::string op = currentToken().value;
        advance();

        int right;

        if (currentToken().type == TokenType::NUMBER)
            right = std::stoi(currentToken().value);
        else
            right = variables[currentToken().value].intValue;

        if (op == "+") left += right;
        if (op == "-") left -= right;
        if (op == "*") left *= right;
        if (op == "/") left /= right;

        advance();
    }

    return left;
}

// TR: Bu metot, karşılaştırma içeren bir koşulu değerlendirir ve sonucun doğru ya da yanlış olduğunu döndürür.
// EN: This method evaluates a condition containing a comparison and returns whether the result is true or false.

bool Interpreter::evaluateCondition()
{
    int left;

    if (currentToken().type == TokenType::NUMBER)
        left = std::stoi(currentToken().value);
    else
        left = variables[currentToken().value].intValue;

    advance(); // operator

    std::string op = currentToken().value;
    advance(); // right value

    int right;

    if (currentToken().type == TokenType::NUMBER)
        right = std::stoi(currentToken().value);
    else
        right = variables[currentToken().value].intValue;

    advance(); // تجاوز ")"

    if (op == ">") return left > right;
    if (op == "<") return left < right;
    if (op == "==") return left == right;
    if (op == ">=") return left >= right;
    if (op == "<=") return left <= right;
    if (op == "!=") return left != right;

    return false;
}


// TR: Bu metot, if ve isteğe bağlı else bloklarını koşula göre çalıştırır.
// EN: This method executes the if block and the optional else block depending on the evaluated condition.

void Interpreter::executeIf(std::stringstream& output)
{
    advance(); // تجاوز "eger"
    advance(); // تجاوز "("

    bool condition = evaluateCondition();

    advance(); // تجاوز "{"

    if (condition)
    {
        while (currentToken().value != "}")
            executeStatement(output);
    }
    else
    {
        while (currentToken().value != "}")
            advance();
    }

    advance(); // تجاوز "}"

    // دعم degilse
    if (currentToken().value == "degilse")
    {
        advance(); // تجاوز "degilse"
        advance(); // تجاوز "{"

        if (!condition)
        {
            while (currentToken().value != "}")
                executeStatement(output);
        }
        else
        {
            while (currentToken().value != "}")
                advance();
        }

        advance(); // تجاوز "}"
    }
}

// TR: Bu metot, while döngüsünü koşul doğru olduğu sürece tekrar tekrar çalıştırır.
// EN: This method executes a while loop repeatedly as long as the condition remains true.

void Interpreter::executeWhile(std::stringstream& output)
{
    advance(); 
    advance(); 

    size_t conditionPos = pos;

    while (true)
    {
        pos = conditionPos;

        bool condition = evaluateCondition();

        advance(); 

        size_t blockStart = pos;

        if (!condition)
        {
            while (currentToken().value != "}")
                advance();

            advance(); 
            break;
        }

        pos = blockStart;

        while (currentToken().value != "}")
            executeStatement(output);
    }
}
// TR: Bu metot, başlangıç, koşul, güncelleme ve blok adımlarını kullanarak for döngüsünü yürütür.
// EN: This method executes a for loop using initialization, condition, update, and block steps.

void Interpreter::executeFor(std::stringstream& output)
{
    advance(); 
    advance(); 

   executeVar();

    size_t conditionPos = pos;

    while (true)
    {
        pos = conditionPos;

        bool condition = evaluateCondition();

        advance(); 

        size_t updatePos = pos;

        while (currentToken().value != "{")
            advance();

        advance(); 

        size_t blockStart = pos;

        if (!condition)
        {
            while (currentToken().value != "}")
                advance();

            advance(); 
            break;
        }

        // ===== 3️⃣ تنفيذ البلوك =====
        pos = blockStart;

        while (currentToken().value != "}")
            executeStatement(output);

        // ===== 4️⃣ تنفيذ التحديث =====
        pos = updatePos;

        // i = i + 1
        std::string varName = currentToken().value;
        advance(); // =
        advance(); // left value

        int value;

        if (currentToken().type == TokenType::NUMBER)
            value = std::stoi(currentToken().value);
        else
            value = variables[currentToken().value].intValue;

        advance(); // operator

        std::string op = currentToken().value;
        advance(); // right value

        int right;

        if (currentToken().type == TokenType::NUMBER)
            right = std::stoi(currentToken().value);
        else
            right = variables[currentToken().value].intValue;

        if (op == "+") value += right;
        if (op == "-") value -= right;
        if (op == "*") value *= right;
        if (op == "/") value /= right;

        variables[varName].intValue = value;

        // عد للشرط من جديد
    }
}

// TR: Bu metot, verilen değişkenin veri türünü çıktı olarak yazar.
// EN: This method prints the data type of the given variable to the output.

void Interpreter::executeTur(std::stringstream& output)
{
    advance(); // تجاوز "tur"
    advance(); // تجاوز "("

    std::string varName = currentToken().value;

    if (variables.find(varName) != variables.end())
        output << variables[varName].type << "\n";
    else
        output << "Undefined variable\n";

    advance(); // تجاوز اسم المتغير
    advance(); // تجاوز ")"
    advance(); // تجاوز ";"
}


// TR: Bu metot, verilen değişkenin boyutunu veya uzunluğunu hesaplayıp çıktı olarak yazar.
// EN: This method calculates and prints the size or length of the given variable.
void Interpreter::executeBoyut(std::stringstream& output)
{
    advance(); // تجاوز "boyut"
    advance(); // تجاوز "("

    std::string varName = currentToken().value;

    if (variables.find(varName) != variables.end())
    {
        if (variables[varName].type == "tamsayi")
            output << sizeof(int) << "\n";
        else if (variables[varName].type == "yazi")
            output << variables[varName].stringValue.size() << "\n";
    }
    else
        output << "Undefined variable\n";

    advance(); // تجاوز اسم المتغير
    advance(); // تجاوز ")"
    advance(); // تجاوز ";"
}

// TR: Bu metot, kullanıcıdan bir giriş alır ve bunu belirtilen değişkene uygun türe göre atar.
// EN: This method reads input from the user and assigns it to the specified variable according to its type.
void Interpreter::executeOku(std::stringstream& output)
{
    advance(); // تجاوز "oku"
    advance(); // تجاوز "("

    QString prompt = "Enter value:";

    // إذا أول توكن هو STRING → نستخدمه كرسالة
    if (currentToken().type == TokenType::STRING)
    {
        prompt = QString::fromStdString(currentToken().value);
        advance(); // تجاوز النص

        if (currentToken().value == ",")
            advance(); // تجاوز الفاصلة
    }

    std::string varName = currentToken().value;

    if (variables.find(varName) != variables.end())
    {
        bool ok;

        QString text = QInputDialog::getText(
            nullptr,
            "Input",
            prompt,
            QLineEdit::Normal,
            "",
            &ok);

        if (ok)
        {
            if (variables[varName].type == "tamsayi")
            {
                variables[varName].intValue = text.toInt();
            }
            else if (variables[varName].type == "yazi")
            {
                variables[varName].stringValue = text.toStdString();
            }
        }
    }
    else
    {
        output << "Undefined variable\n";
    }

    advance(); // اسم المتغير
    advance(); // )
    advance(); // ;
}
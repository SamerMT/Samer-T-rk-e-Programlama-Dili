#include "highlighter.h"

// TR: Bu yapıcı metot, sözdizimi renklendirme kurallarını tanımlar ve anahtar kelimeler, metinler ile sayılar için gerekli biçimlendirmeleri hazırlar.
// EN: This constructor defines the syntax highlighting rules and prepares the required formatting for keywords, strings, and numbers.

Highlighter::Highlighter(QTextDocument* parent)
    : QSyntaxHighlighter(parent)
{
    QTextCharFormat keywordFormat;
    keywordFormat.setForeground(QColor("#569CD6")); // VS Code Blue
    keywordFormat.setFontWeight(QFont::Bold);

    QStringList keywords = {
        "tamsayi", "yazi", "eger", "degilse",
        "iken", "icin", "yaz", "oku",
        "tur", "boyut"
    };

    for (const QString& word : keywords)
    {
        HighlightRule rule;
        rule.pattern = QRegularExpression("\\b" + word + "\\b");
        rule.format = keywordFormat;
        rules.append(rule);
    }

    // Strings
    QTextCharFormat stringFormat;
    stringFormat.setForeground(QColor("#CE9178"));

    HighlightRule stringRule;
    stringRule.pattern = QRegularExpression("\".*\"");
    stringRule.format = stringFormat;
    rules.append(stringRule);


    QTextCharFormat numberFormat;
    numberFormat.setForeground(QColor("#B5CEA8"));

    HighlightRule numberRule;
    numberRule.pattern = QRegularExpression("\\b[0-9]+\\b");
    numberRule.format = numberFormat;
    rules.append(numberRule);
}

// TR: Bu metot, verilen metin bloğu üzerinde tanımlı kuralları uygular ve eşleşen kısımları renklendirir.
// EN: This method applies the defined rules to the given text block and highlights the matching parts.
void Highlighter::highlightBlock(const QString& text)
{
    for (const HighlightRule& rule : rules)
    {
        QRegularExpressionMatchIterator matchIterator = rule.pattern.globalMatch(text);
        while (matchIterator.hasNext())
        {
            QRegularExpressionMatch match = matchIterator.next();
            setFormat(match.capturedStart(), match.capturedLength(), rule.format);
        }
    }
}
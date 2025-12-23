#ifndef QUOTE_COMMON_H
#define QUOTE_COMMON_H

#include <QString>
#include <QList>
#include <QDateTime>

// Структура для цитаты
struct Quote {
    QString text;
    QString author;
    QString category;

    Quote() = default;
    Quote(const QString& t, const QString& a, const QString& c = "")
        : text(t), author(a), category(c) {
    }

    QString toString() const {
        return QString("\"%1\"\n— %2\n").arg(text).arg(author);
    }
};

#endif // QUOTE_COMMON_H
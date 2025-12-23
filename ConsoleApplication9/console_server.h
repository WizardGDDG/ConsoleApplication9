#include "quote_server_core.h"
#include <QCoreApplication>
#include <iostream>
#include <QTextStream>

using namespace std;

int main(int argc, char* argv[]) {
    QCoreApplication app(argc, argv);

    QuoteServerCore server;
    QTextStream cout(stdout);
    QTextStream cin(stdin);

    cout << "=== Сервер генератора цитат ===" << endl;

    // Настройка лимита
    cout << "Введите максимальное количество цитат на клиента (по умолчанию 10): ";
    cout.flush();

    QString limitInput = cin.readLine().trimmed();
    if (!limitInput.isEmpty()) {
        bool ok;
        int limit = limitInput.toInt(&ok);
        if (ok && limit > 0) {
            server.setMaxQuotesPerClient(limit);
        }
    }

    // Запуск сервера
    if (server.startServer()) {
        cout << "Сервер запущен. Для управления используйте команды:" << endl;
        cout << "  add - добавить цитату" << endl;
        cout << "  list - список всех цитат" << endl;
        cout << "  log - показать лог" << endl;
        cout << "  clear - очистить лог" << endl;
        cout << "  exit - завершить работу" << endl;
    }
    else {
        cout << "Не удалось запустить сервер" << endl;
        return 1;
    }

    // Обработка команд администратора
    QObject::connect(&server, &QuoteServerCore::logUpdated, [&cout](const QString& message) {
        cout << message << endl;
        });

    QObject::connect(&server, &QuoteServerCore::clientConnected, [&cout](const QString& clientInfo) {
        cout << ">>> Клиент подключился: " << clientInfo << endl;
        });

    QObject::connect(&server, &QuoteServerCore::clientDisconnected, [&cout](const QString& clientInfo) {
        cout << "<<< Клиент отключился: " << clientInfo << endl;
        });

    // Чтение команд администратора
    QTimer::singleShot(0, [&]() {
        while (true) {
            cout << "server> ";
            cout.flush();

            QString command = cin.readLine().trimmed();

            if (command.isEmpty()) continue;

            if (command.toLower() == "exit" || command.toLower() == "quit") {
                cout << "Завершение работы..." << endl;
                server.stopServer();
                QCoreApplication::quit();
                break;
            }

            if (command.toLower() == "list") {
                QList<Quote> quotes = server.getAllQuotes();
                cout << "\nВсего цитат: " << quotes.size() << endl;
                for (int i = 0; i < quotes.size(); ++i) {
                    cout << i + 1 << ". " << quotes[i].toString().trimmed() << endl;
                }
                continue;
            }

            if (command.toLower() == "add") {
                cout << "Введите текст цитаты: ";
                cout.flush();
                QString text = cin.readLine().trimmed();

                cout << "Введите автора: ";
                cout.flush();
                QString author = cin.readLine().trimmed();

                if (!text.isEmpty() && !author.isEmpty()) {
                    server.addQuote(Quote(text, author));
                    cout << "Цитата добавлена" << endl;
                }
                else {
                    cout << "Ошибка: текст и автор не могут быть пустыми" << endl;
                }
                continue;
            }

            if (command.toLower() == "log") {
                cout << "\n=== Лог сервера ===" << endl;
                cout << server.getLog() << endl;
                continue;
            }

            if (command.toLower() == "clear") {
                server.clearLog();
                cout << "Лог очищен" << endl;
                continue;
            }

            cout << "Неизвестная команда" << endl;
        }
        });

    return app.exec();
}
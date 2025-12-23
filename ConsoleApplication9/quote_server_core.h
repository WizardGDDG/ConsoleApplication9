#ifndef QUOTE_SERVER_CORE_H
#define QUOTE_SERVER_CORE_H

#include "quote_common.h"
#include <QTcpServer>
#include <QTcpSocket>
#include <QObject>
#include <QMap>
#include <QList>
#include <QMutex>

class QuoteServerCore : public QObject {
    Q_OBJECT

public:
    explicit QuoteServerCore(QObject* parent = nullptr);
    ~QuoteServerCore();

    bool startServer(quint16 port = 5555);
    void stopServer();

    void addQuote(const Quote& quote);
    void removeQuote(int index);
    QList<Quote> getAllQuotes() const;

    void setMaxQuotesPerClient(int max) { m_maxQuotesPerClient = max; }
    int getMaxQuotesPerClient() const { return m_maxQuotesPerClient; }

    // Логирование
    QString getLog() const;
    void clearLog();

signals:
    void clientConnected(const QString& clientInfo);
    void clientDisconnected(const QString& clientInfo);
    void quoteSent(const QString& clientInfo, const QString& quote);
    void logUpdated(const QString& message);
    void errorOccurred(const QString& error);

private slots:
    void onNewConnection();
    void onClientReadyRead();
    void onClientDisconnected();

private:
    struct ClientInfo {
        QString address;
        QDateTime connectTime;
        QDateTime disconnectTime;
        int quotesReceived;
        bool connected;
    };

    QTcpServer* m_server;
    QMap<QTcpSocket*, ClientInfo> m_clients;
    QList<Quote> m_quotes;
    QStringList m_log;
    mutable QMutex m_mutex;
    int m_maxQuotesPerClient;

    void initializeQuotes();
    void processClientRequest(QTcpSocket* client, const QString& request);
    Quote getRandomQuote() const;
    void sendToClient(QTcpSocket* client, const QString& message);
    void logMessage(const QString& message);

    static const quint16 DEFAULT_PORT = 5555;
};

#endif // QUOTE_SERVER_CORE_H
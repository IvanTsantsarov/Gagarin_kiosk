#ifndef FTPCLIENT_H
#define FTPCLIENT_H

#include <QObject>
#include "qftp.h"
#include "logger.h"

class FtpClient : public QObject
{
    Q_OBJECT
public:
    explicit FtpClient(QObject *parent = 0);
    ~FtpClient();

    void setConnectionParams(const QString host, const QString user, const QString pass);
    int putFile(const QString remoteFilePath, QByteArray data);
    int getFile(const QString remoteFilePath);
    void listDir(const QString remoteDir);
    void disconnectFtp();

signals:
    void requestFinished(int commandId, bool error, const QByteArray &data = QByteArray(), const QList<QUrlInfo> &fileList = QList<QUrlInfo>());

private slots:
    void progress(qint64 readBytes, qint64 totalBytes);
    void commandStarted(int commandId);
    void commandFinished(int commandId, bool error);
    void listInfo(const QUrlInfo&);

private:
    Logger logger;
    QString host;
    QString user;
    QString password;
    QFtp *ftp;
    QFile file;
    QMap<int, QString> commandMessage;
    bool connecting;
    QList<QUrlInfo> fileList;


    void connectFtp();
};

#endif // FTPCLIENT_H

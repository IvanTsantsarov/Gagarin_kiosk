#include "ftpclient.h"

FtpClient::FtpClient(QObject *parent) :
    QObject(parent),
    logger("FtpClient")
{
    ftp = 0;
    connecting = false;
}

FtpClient::~FtpClient()
{
    disconnectFtp();
}

void FtpClient::setConnectionParams(const QString host, const QString user, const QString pass)
{
    disconnectFtp();
    this->host = host;
    this->user = user;
    this->password = pass; 
}

void FtpClient::connectFtp()
{
    if(!ftp) {
        logger.debug("Creating FTP client");
        ftp = new QFtp(this);
        connect(ftp, SIGNAL(commandStarted(int)), SLOT(commandStarted(int)));
        connect(ftp, SIGNAL(commandFinished(int,bool)), SLOT(commandFinished(int,bool)));
        connect(ftp, SIGNAL(dataTransferProgress(qint64,qint64)), SLOT(progress(qint64,qint64)));
        connect(ftp, SIGNAL(listInfo(QUrlInfo)), SLOT(listInfo(QUrlInfo)));
    }
    if(!connecting && ftp->state() == QFtp::Unconnected) {
        connecting = true;
        int commandId = ftp->connectToHost(host);
        commandMessage.insert(commandId, QString("Connecting to ftp://%1 ...").arg(host));
        ftp->login(user, password);
    }
}

void FtpClient::disconnectFtp()
{
    if (ftp) {
        ftp->abort();
        ftp->deleteLater();
        ftp = 0;
        commandMessage.clear();
        connecting = false;
    }
}

int FtpClient::putFile(const QString remoteFilePath, QByteArray data)
{
    connectFtp();
    ftp->setTransferMode(QFtp::Active);
    QBuffer *buffer = new QBuffer(new QByteArray(data));
    buffer->open(QIODevice::ReadOnly);
    int commandId = ftp->put(buffer, remoteFilePath);
    commandMessage.insert(commandId, QString("Put file: %1 with lenght: %2 ...").arg(remoteFilePath).arg(data.length()));
    return commandId;
}

int FtpClient::getFile(const QString remoteFilePath)
{
    connectFtp();
    ftp->setTransferMode(QFtp::Active);
    int commandId = ftp->get(remoteFilePath);
    commandMessage.insert(commandId, QString("Get file: %1 ...").arg(remoteFilePath));
    return commandId;
}

void FtpClient::listDir(const QString remoteDir)
{
    connectFtp();
    ftp->setTransferMode(QFtp::Active);
    fileList.clear();;
    int commandId = ftp->list(remoteDir);
    commandMessage.insert(commandId, QString("List dir: %1 ...").arg(remoteDir));
}

void FtpClient::listInfo(const QUrlInfo& url)
{
    fileList.append(url);
}

void FtpClient::commandStarted(int commandId)
{
    QString logMessage = commandMessage.value(commandId, NULL);
    if(logMessage != NULL) {
        logger.debug(logMessage);
        commandMessage.remove(commandId);
    }
}

void FtpClient::commandFinished(int, bool error)
{
    if(error) {
        switch (ftp->currentCommand()) {
        case QFtp::ConnectToHost:
            connecting = false;
            logger.error("!!! Connecting to host failed !!!");
            break;
        case QFtp::Login:
            logger.error("!!! Can't login. Check username and password in configuration file. !!!");
            break;
        case QFtp::Get:
        case QFtp::Put:
            logger.error(QString("Command error: %1").arg(ftp->errorString()));
            break;
        default:
            logger.error(ftp->errorString());
            break;
        }
        emit requestFinished(ftp->currentCommand(), true);
    } else {
        QByteArray bReaded;
        QString logMessage = NULL;
        switch (ftp->currentCommand()) {
        case QFtp::ConnectToHost:
            connecting = false;
            logMessage = "ConnectToHost OK";
            break;
        case QFtp::Login:
            logMessage = "Login OK.";
            break;
        case QFtp::Get:
            bReaded = ftp->readAll();
            logger.debug(QString("Get OK. Readed %1 bytes.").arg(bReaded.length()));
            emit requestFinished(ftp->currentCommand(), false, bReaded);
            break;
        case QFtp::Put:
            logger.debug("Put OK.");
            emit requestFinished(ftp->currentCommand(), false);
            break;
        case QFtp::List:
            logger.debug(QString("List OK. Lisetd %1 files.").arg(fileList.length()));
            emit requestFinished(ftp->currentCommand(), false, NULL, fileList);
            break;
        case QFtp::SetTransferMode:
            logMessage = "SetTransferMode OK";
            break;
        default:
            logger.warning(QString("Unknown FTP command finished. Command type: %1").arg(ftp->currentCommand()));
            break;
        }
        if(logMessage != NULL) {
            logger.debug(logMessage);
        }
    }
}


/**
 * @brief FtpClient::progress
 * @param readBytes
 * @param totalBytes
 */
void FtpClient::progress(qint64, qint64)
{
    //logDebug(QString("Transfer progress: %1 of %2").arg(readBytes).arg(totalBytes));
}




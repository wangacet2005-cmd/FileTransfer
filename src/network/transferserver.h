#pragma once
#include <QObject>
#include <QTcpServer>

class TransferServer : public QObject {
Q_OBJECT
public:
    explicit TransferServer(QObject *parent = nullptr);
};

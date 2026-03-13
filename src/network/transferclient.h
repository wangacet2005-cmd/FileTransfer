#pragma once
#include <QObject>
#include <QTcpServer>

class TransferClient : public QObject {
Q_OBJECT
public:
    explicit TransferClient(QObject *parent = nullptr);
};

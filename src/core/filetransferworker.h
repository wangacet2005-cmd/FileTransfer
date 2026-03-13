#pragma once
#include <QObject>
#include <QTcpServer>

class FiletransferWorker : public QObject {
Q_OBJECT
public:
    explicit FiletransferWorker(QObject *parent = nullptr);
};

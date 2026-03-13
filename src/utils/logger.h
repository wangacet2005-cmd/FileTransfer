#pragma once
#include <QObject>
#include <QTcpServer>

class Logger : public QObject {
Q_OBJECT
public:
    explicit Logger(QObject *parent = nullptr);
};

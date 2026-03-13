#pragma once
#include <QObject>
#include <QTcpServer>

class Config : public QObject {
Q_OBJECT
public:
    explicit Config(QObject *parent = nullptr);
};
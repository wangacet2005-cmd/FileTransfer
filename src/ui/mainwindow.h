#pragma once
#include <QMainWindow>
#include <QTableView>
#include <QStandardItemModel>
#include <QProgressBar>
#include <QLabel>
#include <QPushButton>
#include <QToolBar>
#include <QStatusBar>

class MainWindow : public QMainWindow {
Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void onAddFiles();
    void onStartServer();
    void onConnectToServer();

private:
    void setupUI();
    void setupToolBar();
    void setupStatusBar();

    // 文件列表
    QTableView *m_fileTable;
    QStandardItemModel *m_fileModel;

    // 工具栏按钮
    QPushButton *m_addFilesBtn;
    QPushButton *m_serverBtn;
    QPushButton *m_connectBtn;

    // 状态栏
    QLabel *m_statusLabel;
    QProgressBar *m_totalProgress;
};

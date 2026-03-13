#include "ui/mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFileDialog>
#include <QHeaderView>
#include <QFileInfo>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    setWindowTitle("FileTransfer v1.0");
    resize(800, 500);
    setupUI();
    setupToolBar();
    setupStatusBar();
}

void MainWindow::setupUI() {
    auto *central = new QWidget(this);
    setCentralWidget(central);

    // 文件列表
    m_fileModel = new QStandardItemModel(0, 4, this);
    m_fileModel->setHorizontalHeaderLabels({"文件名", "大小", "进度", "状态"});

    m_fileTable = new QTableView(central);
    m_fileTable->setModel(m_fileModel);
    m_fileTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_fileTable->horizontalHeader()->setStretchLastSection(true);
    m_fileTable->setColumnWidth(0, 250);
    m_fileTable->setColumnWidth(1, 100);
    m_fileTable->setColumnWidth(2, 100);

    auto *layout = new QVBoxLayout(central);
    layout->addWidget(m_fileTable);
}

void MainWindow::setupToolBar() {
    auto *toolbar = addToolBar("主工具栏");
    toolbar->setMovable(false);

    m_addFilesBtn = new QPushButton("添加文件");
    m_serverBtn   = new QPushButton("启动接收");
    m_connectBtn  = new QPushButton("连接发送");

    toolbar->addWidget(m_addFilesBtn);
    toolbar->addSeparator();
    toolbar->addWidget(m_serverBtn);
    toolbar->addWidget(m_connectBtn);

    connect(m_addFilesBtn, &QPushButton::clicked, this, &MainWindow::onAddFiles);
    connect(m_serverBtn,   &QPushButton::clicked, this, &MainWindow::onStartServer);
    connect(m_connectBtn,  &QPushButton::clicked, this, &MainWindow::onConnectToServer);
}

void MainWindow::setupStatusBar() {
    m_statusLabel = new QLabel("就绪");
    m_totalProgress = new QProgressBar;
    m_totalProgress->setRange(0, 100);
    m_totalProgress->setValue(0);
    m_totalProgress->setMaximumWidth(200);

    statusBar()->addWidget(m_statusLabel, 1);
    statusBar()->addPermanentWidget(m_totalProgress);
}

void MainWindow::onAddFiles() {
    QStringList files = QFileDialog::getOpenFileNames(this, "选择文件");
    for (const QString &path : files) {
        QFileInfo fi(path);
        int row = m_fileModel->rowCount();
        m_fileModel->appendRow({
                                       new QStandardItem(fi.fileName()),
                                       new QStandardItem(QString::number(fi.size() / 1024) + " KB"),
                                       new QStandardItem("0%"),
                                       new QStandardItem("等待中")
                               });
        // 存完整路径到 UserRole，后面传输时取
        m_fileModel->item(row, 0)->setData(path, Qt::UserRole);
    }
    m_statusLabel->setText(QString("已添加 %1 个文件").arg(files.size()));
}

void MainWindow::onStartServer() {
    // Day 12 实现
    m_statusLabel->setText("服务器已启动，等待连接...");
    m_serverBtn->setEnabled(false);
}

void MainWindow::onConnectToServer() {
    // Day 13 实现
    m_statusLabel->setText("正在连接...");
}
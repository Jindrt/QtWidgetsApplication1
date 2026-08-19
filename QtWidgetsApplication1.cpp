#include "QtWidgetsApplication1.h"
#include <QFileDialog>
#include <QCryptographicHash>
#include <QFile>
#include <QFileInfo>
#include <QMessageBox>
#include <QDateTime>
#include <QProgressBar>
#include <QTextEdit>
#include <QListWidget>
#include <QStackedWidget>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QCoreApplication>
#include <QStandardPaths>      // ← 加上这一行！
#include <QFileSystemWatcher>  // ← 这一行也检查一下是否有了
#include <QDir>                // ← 这一行也检查一下

QtWidgetsApplication1::QtWidgetsApplication1(QWidget* parent)
    : QMainWindow(parent)
{
    setupUI();
}

QtWidgetsApplication1::~QtWidgetsApplication1()
{
}

void QtWidgetsApplication1::setupUI()
{
    // 设置窗口标题和大小
    setWindowTitle("火绒安全 - 个人安全扫描器");
    setMinimumSize(900, 600);
    resize(1000, 700);

    // 设置窗口背景色
    QPalette pal = palette();
    pal.setColor(QPalette::Window, QColor(245, 245, 245));
    setAutoFillBackground(true);
    setPalette(pal);

    // 主布局：水平布局，左侧菜单 + 右侧内容
    QWidget* centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QHBoxLayout* mainLayout = new QHBoxLayout(centralWidget);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // 创建左侧菜单
    createLeftMenu();
    // 创建右侧内容
    createRightContent();

    mainLayout->addWidget(menuList, 1);
    mainLayout->addWidget(contentStack, 4);

    // 默认选中第一项
    menuList->setCurrentRow(0);
    onMenuChanged(0);


    watcher = new QFileSystemWatcher(this);
    // 这里以监控“下载”文件夹为例，你可以通过 QFileDialog 让用户选择
    monitoredDir = QStandardPaths::writableLocation(QStandardPaths::DownloadLocation);

    if (!monitoredDir.isEmpty() && QDir(monitoredDir).exists()) {
        watcher->addPath(monitoredDir);
        connect(watcher, &QFileSystemWatcher::directoryChanged,
            this, &QtWidgetsApplication1::onDirectoryChanged);
        // 在状态栏或日志中显示监控已启动
        scanResult->append("实时监控已启动，正在监控: " + monitoredDir);
    }
    else {
        scanResult->append("警告：无法监控下载文件夹，请检查路径。");
    }
}

void QtWidgetsApplication1::createLeftMenu()
{
    menuList = new QListWidget(this);
    menuList->setFixedWidth(180);
    menuList->setStyleSheet(
        "QListWidget {"
        "    background-color: #2b2b2b;"
        "    color: #cccccc;"
        "    border: none;"
        "    outline: none;"
        "    font-size: 14px;"
        "}"
        "QListWidget::item {"
        "    padding: 15px 20px;"
        "    border-bottom: 1px solid #3a3a3a;"
        "}"
        "QListWidget::item:selected {"
        "    background-color: #1e90ff;"
        "    color: white;"
        "    border-left: 4px solid #ff6a00;"
        "}"
        "QListWidget::item:hover {"
        "    background-color: #3a3a3a;"
        "}"
    );

    QStringList items;
    items << "🛡️ 安全状态"
        << "🔍 病毒查杀"
        << "🛡️ 防护中心"
        << "📁 隔离区"
        << "⚙️ 信任区"
        << "📊 扫描日志";

    for (const QString& item : items) {
        menuList->addItem(item);
    }

    connect(menuList, &QListWidget::currentRowChanged,
        this, &QtWidgetsApplication1::onMenuChanged);
}

void QtWidgetsApplication1::createRightContent()
{
    contentStack = new QStackedWidget(this);
    contentStack->setStyleSheet(
        "QWidget { background-color: #ffffff; }"
        "QLabel { color: #333333; }"
        "QPushButton {"
        "    background-color: #1e90ff;"
        "    color: white;"
        "    border: none;"
        "    padding: 8px 20px;"
        "    border-radius: 4px;"
        "    font-size: 14px;"
        "}"
        "QPushButton:hover { background-color: #187bcd; }"
        "QPushButton:pressed { background-color: #1468b0; }"
        "QTextEdit {"
        "    border: 1px solid #ddd;"
        "    border-radius: 4px;"
        "    padding: 8px;"
        "    font-family: Consolas;"
        "    font-size: 12px;"
        "}"
        "QProgressBar {"
        "    border: 1px solid #ddd;"
        "    border-radius: 4px;"
        "    text-align: center;"
        "    height: 20px;"
        "}"
        "QProgressBar::chunk {"
        "    background-color: #1e90ff;"
        "    border-radius: 4px;"
        "}"
    );

    // ==================== 页面1：安全状态 ====================
    QWidget* pageStatus = new QWidget();
    QVBoxLayout* statusLayout = new QVBoxLayout(pageStatus);
    statusLayout->setAlignment(Qt::AlignCenter);

    statusIcon = new QLabel("✅", pageStatus);
    statusIcon->setStyleSheet("font-size: 80px;");
    statusIcon->setAlignment(Qt::AlignCenter);

    statusText = new QLabel("您的电脑处于安全状态", pageStatus);
    statusText->setStyleSheet("font-size: 28px; font-weight: bold; color: #28a745;");
    statusText->setAlignment(Qt::AlignCenter);

    statusDetail = new QLabel("已保护您的电脑 0 天 0 小时 0 分钟", pageStatus);
    statusDetail->setStyleSheet("font-size: 16px; color: #666;");
    statusDetail->setAlignment(Qt::AlignCenter);

    statusLayout->addWidget(statusIcon);
    statusLayout->addWidget(statusText);
    statusLayout->addWidget(statusDetail);
    contentStack->addWidget(pageStatus);

    // ==================== 页面2：病毒查杀 ====================
    QWidget* pageScan = new QWidget();
    QVBoxLayout* scanLayout = new QVBoxLayout(pageScan);
    scanLayout->setContentsMargins(30, 30, 30, 30);
    scanLayout->setSpacing(20);

    QLabel* scanTitle = new QLabel("🔍 病毒查杀", pageScan);
    scanTitle->setStyleSheet("font-size: 22px; font-weight: bold; color: #333;");

    QHBoxLayout* btnLayout = new QHBoxLayout();
    scanFileBtn = new QPushButton("📄 扫描文件", pageScan);
    scanFolderBtn = new QPushButton("📁 扫描文件夹", pageScan);
    btnLayout->addWidget(scanFileBtn);
    btnLayout->addWidget(scanFolderBtn);
    btnLayout->addStretch();

    scanProgress = new QProgressBar(pageScan);
    scanProgress->setRange(0, 100);
    scanProgress->setValue(0);
    scanProgress->setVisible(false);

    QLabel* resultLabel = new QLabel("扫描结果：", pageScan);
    resultLabel->setStyleSheet("font-size: 14px; font-weight: bold; color: #333;");

    scanResult = new QTextEdit(pageScan);
    scanResult->setReadOnly(true);
    scanResult->setMinimumHeight(200);
    scanResult->setPlaceholderText("点击上方按钮开始扫描...");

    scanLayout->addWidget(scanTitle);
    scanLayout->addLayout(btnLayout);
    scanLayout->addWidget(scanProgress);
    scanLayout->addWidget(resultLabel);
    scanLayout->addWidget(scanResult);
    contentStack->addWidget(pageScan);

    // ==================== 页面3：防护中心 ====================
    QWidget* pageProtect = new QWidget();
    QVBoxLayout* protectLayout = new QVBoxLayout(pageProtect);
    protectLayout->setContentsMargins(30, 30, 30, 30);
    protectLayout->setSpacing(20);

    QLabel* protectTitle = new QLabel("🛡️ 防护中心", pageProtect);
    protectTitle->setStyleSheet("font-size: 22px; font-weight: bold; color: #333;");

    protectStatus = new QLabel("✅ 所有防护已开启", pageProtect);
    protectStatus->setStyleSheet("font-size: 18px; color: #28a745;");

    QStringList protectItems;
    protectItems << "文件实时监控  ✅ 已开启";
    protectItems << "恶意行为监控  ✅ 已开启";
    protectItems << "网络入侵拦截  ✅ 已开启";
    protectItems << "U盘防护      ✅ 已开启";

    for (const QString& item : protectItems) {
        QLabel* lbl = new QLabel(item, pageProtect);
        lbl->setStyleSheet("font-size: 14px; padding: 8px 0; border-bottom: 1px solid #eee;");
        protectLayout->addWidget(lbl);
    }
    protectLayout->addStretch();
    contentStack->addWidget(pageProtect);

    // ==================== 页面4：隔离区 ====================
    QWidget* pageQuarantine = new QWidget();
    QVBoxLayout* quarantineLayout = new QVBoxLayout(pageQuarantine);
    quarantineLayout->setContentsMargins(30, 30, 30, 30);
    quarantineLayout->setSpacing(20);

    QLabel* quarantineTitle = new QLabel("📁 隔离区", pageQuarantine);
    quarantineTitle->setStyleSheet("font-size: 22px; font-weight: bold; color: #333;");

    QLabel* quarantineEmpty = new QLabel("隔离区暂无文件", pageQuarantine);
    quarantineEmpty->setStyleSheet("font-size: 16px; color: #999;");
    quarantineEmpty->setAlignment(Qt::AlignCenter);

    quarantineLayout->addWidget(quarantineTitle);
    quarantineLayout->addWidget(quarantineEmpty);
    quarantineLayout->addStretch();
    contentStack->addWidget(pageQuarantine);

    // ==================== 页面5：信任区 ====================
    QWidget* pageTrust = new QWidget();
    QVBoxLayout* trustLayout = new QVBoxLayout(pageTrust);
    trustLayout->setContentsMargins(30, 30, 30, 30);
    trustLayout->setSpacing(20);

    QLabel* trustTitle = new QLabel("⚙️ 信任区", pageTrust);
    trustTitle->setStyleSheet("font-size: 22px; font-weight: bold; color: #333;");

    trustList = new QTextEdit(pageTrust);
    trustList->setReadOnly(true);
    trustList->setMinimumHeight(200);
    trustList->setPlaceholderText("您信任的文件将在此处列出...");

    trustLayout->addWidget(trustTitle);
    trustLayout->addWidget(trustList);
    contentStack->addWidget(pageTrust);

    // ==================== 页面6：扫描日志 ====================
    QWidget* pageLog = new QWidget();
    QVBoxLayout* logLayout = new QVBoxLayout(pageLog);
    logLayout->setContentsMargins(30, 30, 30, 30);
    logLayout->setSpacing(20);

    QLabel* logTitle = new QLabel("📊 扫描日志", pageLog);
    logTitle->setStyleSheet("font-size: 22px; font-weight: bold; color: #333;");

    QTextEdit* logContent = new QTextEdit(pageLog);
    logContent->setReadOnly(true);
    logContent->setMinimumHeight(200);
    logContent->append("暂无扫描日志");
    logContent->setStyleSheet("font-family: Consolas; font-size: 12px;");

    logLayout->addWidget(logTitle);
    logLayout->addWidget(logContent);
    contentStack->addWidget(pageLog);

    // ========== 连接信号 ==========
    connect(scanFileBtn, &QPushButton::clicked, this, &QtWidgetsApplication1::onScanFileClicked);
    connect(scanFolderBtn, &QPushButton::clicked, this, &QtWidgetsApplication1::onScanFolderClicked);
}

void QtWidgetsApplication1::onMenuChanged(int index)
{
    contentStack->setCurrentIndex(index);
}

void QtWidgetsApplication1::onScanFileClicked()
{
    QString filePath = QFileDialog::getOpenFileName(this, "请选择要扫描的文件", "", "所有文件 (*.*)");
    if (filePath.isEmpty()) {
        return;
    }

    scanResult->clear();
    scanResult->append("🔍 正在扫描文件...");
    scanResult->append("📂 文件路径: " + filePath);

    QFileInfo fileInfo(filePath);
    scanResult->append("📄 文件名: " + fileInfo.fileName());
    scanResult->append("📏 文件大小: " + QString::number(fileInfo.size()) + " 字节");

    // 计算 MD5
    scanResult->append("⏳ 正在计算哈希值...");
    QString md5 = calculateFileMD5(filePath);
    QString sha256 = calculateFileSHA256(filePath);

    scanResult->append("🔑 MD5: " + md5);
    scanResult->append("🔑 SHA-256: " + sha256);
    scanResult->append("✅ 扫描完成！");

    // 模拟进度条
    scanProgress->setVisible(true);
    for (int i = 0; i <= 100; i += 20) {
        scanProgress->setValue(i);
        QCoreApplication::processEvents();
    }
    scanProgress->setVisible(false);

    // 在显示完结果后，可以尝试模拟隔离
    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "检测到文件",
        "是否将此文件隔离？\n" + filePath,
        QMessageBox::Yes | QMessageBox::No);
    if (reply == QMessageBox::Yes) {
        // 1. 在程序目录下创建 Quarantine 文件夹
        QDir dir;
        QString quarantinePath = QCoreApplication::applicationDirPath() + "/Quarantine";
        if (!dir.exists(quarantinePath)) {
            dir.mkdir(quarantinePath);
        }

        // 2. 将文件复制到隔离区并加密（这里简单改为复制，并记录原路径）
        QFileInfo info(filePath);
        QString destFile = quarantinePath + "/" + info.fileName() + ".quar";
        if (QFile::copy(filePath, destFile)) {
            // 3. 删除原文件（实现隔离）
            if (QFile::remove(filePath)) {
                scanResult->append("文件已被隔离: " + filePath);
            }
            else {
                scanResult->append("警告：隔离失败，无法删除原文件。");
            }
        }
        else {
            scanResult->append("错误：无法复制文件到隔离区。");
        }
    }
}

void QtWidgetsApplication1::onScanFolderClicked()
{
    QString folderPath = QFileDialog::getExistingDirectory(this, "请选择要扫描的文件夹");
    if (folderPath.isEmpty()) {
        return;
    }

    scanResult->clear();
    scanResult->append("🔍 正在扫描文件夹...");
    scanResult->append("📂 文件夹路径: " + folderPath);
    scanResult->append("⏳ 功能开发中...");
    scanResult->append("💡 提示: 可遍历文件夹内所有文件并逐一计算哈希");
}

QString QtWidgetsApplication1::calculateFileMD5(const QString& filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        return "无法读取文件";
    }

    QCryptographicHash hash(QCryptographicHash::Md5);
    if (!hash.addData(&file)) {
        file.close();
        return "计算失败";
    }
    file.close();
    return hash.result().toHex().toUpper();
}

QString QtWidgetsApplication1::calculateFileSHA256(const QString& filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        return "无法读取文件";
    }

    QCryptographicHash hash(QCryptographicHash::Sha256);
    if (!hash.addData(&file)) {
        file.close();
        return "计算失败";
    }
    file.close();
    return hash.result().toHex().toUpper();
}

// 实现槽函数，处理目录变化事件
void QtWidgetsApplication1::onDirectoryChanged(const QString& path)
{
    // 当监控目录发生变化时，简单提示并列出当前目录下的文件
    QDir dir(path);
    QStringList files = dir.entryList(QDir::Files | QDir::NoDotAndDotDot);
    QString currentTime = QDateTime::currentDateTime().toString("hh:mm:ss");

    scanResult->append(QString("[%1] 目录发生变化: %2，当前文件数: %3")
        .arg(currentTime).arg(path).arg(files.count()));

    // 这里可以进一步添加逻辑：比如对新文件自动计算哈希
}
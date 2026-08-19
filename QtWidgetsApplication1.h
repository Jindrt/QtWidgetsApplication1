#pragma once
#include <QtWidgets/QMainWindow>
#include <QListWidget>
#include <QStackedWidget>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFileDialog>
#include <QCryptographicHash>
#include <QFile>
#include <QProgressBar>
#include <QTextEdit>
// 在文件顶部添加
#include <QFileSystemWatcher>
#include <QFile>
#include <QDateTime>


class QtWidgetsApplication1 : public QMainWindow
{
    Q_OBJECT

public:
    QtWidgetsApplication1(QWidget* parent = nullptr);
    ~QtWidgetsApplication1();

private slots:
    void onMenuChanged(int index);
    void onScanFileClicked();
    void onScanFolderClicked();
    void onDirectoryChanged(const QString& path); // 当目录内容发生变化时触发

private:
    void setupUI();
    void createLeftMenu();
    void createRightContent();
    QString calculateFileMD5(const QString& filePath);
    QString calculateFileSHA256(const QString& filePath);

    // 左侧菜单
    QListWidget* menuList;

    // 右侧内容区域（堆叠窗口，切换不同页面）
    QStackedWidget* contentStack;

    // 安全状态页面
    QLabel* statusIcon;
    QLabel* statusText;
    QLabel* statusDetail;

    // 病毒查杀页面
    QPushButton* scanFileBtn;
    QPushButton* scanFolderBtn;
    QProgressBar* scanProgress;
    QTextEdit* scanResult;

    // 防护中心页面
    QLabel* protectStatus;

    // 信任区页面
    QTextEdit* trustList;

    QFileSystemWatcher* watcher; // 文件监控器
    QString monitoredDir;        // 被监控的文件夹路径
};
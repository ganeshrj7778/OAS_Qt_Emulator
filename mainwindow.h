#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTcpServer>
#include <QTcpSocket>
#include <QTimer>
#include <QDialog>
#include "ui_network.h"

#define OAS_COUNT 6

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void sendOASData();

private:
    Ui::MainWindow *ui;

    Ui::Network networkUi;  // ui is the name of the UI class generated from the .ui file
    QDialog dialog;

    QString serverIP;

    struct OASServer
    {
        QTcpServer* server;

        QTcpSocket* client;

        quint16 port;
    };

    QVector<OASServer> m_oasServers;

    QTimer* m_sendTimer;

    void startServers();
    void stopServers();

    QString createISADI(
            double distance,
            double energy,
            double correlation,
            double temperature);

    QString calculateChecksum(const QString& sentence);
};
#endif // MAINWINDOW_H

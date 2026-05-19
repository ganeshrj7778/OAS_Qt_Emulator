#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    m_sendTimer = new QTimer(this);

    connect(m_sendTimer, &QTimer::timeout, this, &MainWindow::sendOASData);

    ui->oas1_distance->setRange(0.2, 250);
    ui->oas1_distance->setSingleStep(0.1);
    ui->oas2_distance->setRange(0.2, 250);
    ui->oas2_distance->setSingleStep(0.1);
    ui->oas3_distance->setRange(0.2, 250);
    ui->oas3_distance->setSingleStep(0.1);
    ui->oas4_distance->setRange(0.2, 250);
    ui->oas4_distance->setSingleStep(0.1);
    ui->oas5_distance->setRange(0.2, 250);
    ui->oas5_distance->setSingleStep(0.1);
    ui->oas6_distance->setRange(0.2, 250);
    ui->oas6_distance->setSingleStep(0.1);

    ui->oas1_distance->setValue(120);
    ui->oas2_distance->setValue(120);
    ui->oas3_distance->setValue(120);
    ui->oas4_distance->setValue(120);
    ui->oas5_distance->setValue(120);
    ui->oas6_distance->setValue(120);

    ui->oas1_energy->setRange(0,1);
    ui->oas1_energy->setSingleStep(0.1);
    ui->oas2_energy->setRange(0,1);
    ui->oas2_energy->setSingleStep(0.1);
    ui->oas3_energy->setRange(0,1);
    ui->oas3_energy->setSingleStep(0.1);
    ui->oas4_energy->setRange(0,1);
    ui->oas4_energy->setSingleStep(0.1);
    ui->oas5_energy->setRange(0,1);
    ui->oas5_energy->setSingleStep(0.1);
    ui->oas6_energy->setRange(0,1);
    ui->oas6_energy->setSingleStep(0.1);

    ui->oas1_correlation->setRange(0,1);
    ui->oas1_correlation->setSingleStep(0.1);
    ui->oas2_correlation->setRange(0,1);
    ui->oas2_correlation->setSingleStep(0.1);
    ui->oas3_correlation->setRange(0,1);
    ui->oas3_correlation->setSingleStep(0.1);
    ui->oas4_correlation->setRange(0,1);
    ui->oas4_correlation->setSingleStep(0.1);
    ui->oas5_correlation->setRange(0,1);
    ui->oas5_correlation->setSingleStep(0.1);
    ui->oas6_correlation->setRange(0,1);
    ui->oas6_correlation->setSingleStep(0.1);

    ui->oas1_temperature->setRange(-10, 60);
    ui->oas1_temperature->setSingleStep(1);
    ui->oas1_temperature->setValue(20);
    ui->oas2_temperature->setRange(-10, 60);
    ui->oas2_temperature->setSingleStep(1);
    ui->oas2_temperature->setValue(20);
    ui->oas3_temperature->setRange(-10, 60);
    ui->oas3_temperature->setSingleStep(1);
    ui->oas3_temperature->setValue(20);
    ui->oas4_temperature->setRange(-10, 60);
    ui->oas4_temperature->setSingleStep(1);
    ui->oas4_temperature->setValue(20);
    ui->oas5_temperature->setRange(-10, 60);
    ui->oas5_temperature->setSingleStep(1);
    ui->oas5_temperature->setValue(20);
    ui->oas6_temperature->setRange(-10, 60);
    ui->oas6_temperature->setSingleStep(1);
    ui->oas6_temperature->setValue(20);

    connect(ui->network, &QPushButton::clicked, this, [this](){
        // Show the dialog
        dialog.exec();
    });

    // Create a dialog object and load the UI from the .ui file
    networkUi.setupUi(&dialog);  // Set up the dialog UI

    dialog.setWindowTitle("OAS Server IP Configuration");

    connect(networkUi.start, &QPushButton::clicked, this, [this]()
    {
        this->serverIP = networkUi.ip->text();
        startServers();
        m_sendTimer->start(ui->oas_frequency->value());
    });

    connect(networkUi.close, &QPushButton::clicked, this , [this]()
    {
        dialog.accept();
    });

    connect(ui->quit, &QPushButton::clicked, this, [this]()
    {
        close();
    });

    connect(networkUi.stop, &QPushButton::clicked, this, [this]()
    {
        stopServers();
        m_sendTimer->stop();
    });

    ui->oas_frequency->setRange(100, 2000);
    ui->oas_frequency->setSingleStep(1);
    ui->oas_frequency->setValue(1000);

    networkUi.ip->setText(QHostAddress(QHostAddress::Any).toString());
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::startServers()
{
    for(int i = 0; i < OAS_COUNT; i++)
    {
        OASServer oas;

        oas.server = new QTcpServer(this);

        oas.client = nullptr;

        oas.port = 7000 + i;

        connect(oas.server, &QTcpServer::newConnection, this,[this, i]()
        {
            auto socket = m_oasServers[i].server->nextPendingConnection();

            m_oasServers[i].client = socket;

            qDebug()
                << "OAS"
                << i+1
                << "Client Connected";
        });

        if(oas.server->listen(QHostAddress(this->serverIP), oas.port))
        {
            qDebug()
                << "Listening On:"
                << oas.server->serverAddress().toString()
                << oas.port
                << "for OAS"+QString::number(i+1);
        }
        else
        {
            qDebug()
                << "Listen Failed:"
                << oas.port;
        }

        m_oasServers.push_back(oas);
    }
}

void MainWindow::stopServers()
{
    for(auto &oas : m_oasServers)
    {
        // Disconnect and cleanup client
        if(oas.client)
        {
            if(oas.client->isOpen())
            {
                oas.client->disconnectFromHost();

                if(oas.client->state() != QAbstractSocket::UnconnectedState)
                {
                    oas.client->waitForDisconnected(1000);
                }
            }

            oas.client->deleteLater();
            oas.client = nullptr;
        }

        // Stop server
        if(oas.server)
        {
            if(oas.server->isListening())
            {
                oas.server->close();
            }

            oas.server->deleteLater();
            oas.server = nullptr;
        }
    }

    m_oasServers.clear();

    qDebug() << "All OAS servers stopped and vector cleared";
}

QString MainWindow::calculateChecksum(
        const QString& sentence)
{
    unsigned char checksum = 0;

    for(const auto& ch : sentence)
    {
        checksum ^= ch.toLatin1();
    }

    return QString("%1")
            .arg(checksum,
                 2,
                 16,
                 QLatin1Char('0'))
            .toUpper();
}

QString MainWindow::createISADI(
        double distance,
        double energy,
        double correlation,
        double temperature)
{
    QString body =
        QString("ISADI,%1,M,%2,%3,%4,C")
        .arg(distance, 0, 'f', 3)
        .arg(energy, 0, 'f', 4)
        .arg(correlation, 0, 'f', 4)
        .arg(temperature, 0, 'f', 1);

    QString checksum = calculateChecksum(body);

    return "$" + body + "*" + checksum + "\r\n";
}

void MainWindow::sendOASData()
{
    QVector<double> distances =
    {
        ui->oas1_distance->value(),
        ui->oas2_distance->value(),
        ui->oas3_distance->value(),
        ui->oas4_distance->value(),
        ui->oas5_distance->value(),
        ui->oas6_distance->value()
    };

    QVector<double> energies =
    {
        ui->oas1_energy->value(),
        ui->oas2_energy->value(),
        ui->oas3_energy->value(),
        ui->oas4_energy->value(),
        ui->oas5_energy->value(),
        ui->oas6_energy->value()
    };

    QVector<double> correlations =
    {
        ui->oas1_correlation->value(),
        ui->oas2_correlation->value(),
        ui->oas3_correlation->value(),
        ui->oas4_correlation->value(),
        ui->oas5_correlation->value(),
        ui->oas6_correlation->value()
    };

    QVector<double> temperatures =
    {
        ui->oas1_temperature->value(),
        ui->oas2_temperature->value(),
        ui->oas3_temperature->value(),
        ui->oas4_temperature->value(),
        ui->oas5_temperature->value(),
        ui->oas6_temperature->value()
    };

    for(int i = 0; i < m_oasServers.size(); i++)
    {
        auto client = m_oasServers[i].client;

        if(client && client->state() == QAbstractSocket::ConnectedState)
        {
            QString msg =
                createISADI(
                    distances[i],
                    energies[i],
                    correlations[i],
                    temperatures[i]);

            client->write(msg.toUtf8());

            client->flush();

            qDebug()
                << "TX OAS"
                << i+1
                << msg.trimmed();
        }
    }
}


#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDateTime>
#include <QTimer>


MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{

    ui->setupUi(this);
    offline_udp = new QUdpSocket(this);
    offline_udp->bind(9999);
    connect(offline_udp, SIGNAL(readyRead()),SLOT(ProcessOffline()));

    peer_udp = new QUdpSocket(this);
    peer_udp->bind(6500);
    connect(peer_udp, SIGNAL(readyRead()),SLOT(ProcessPeer()));

    m_pudp = new QUdpSocket(this);
    m_pudp->bind(ui->spinBox->value());
    connect(m_pudp, SIGNAL(readyRead()),SLOT(slotGetDatagrams()));
    connect(ui->lineEdit_text, SIGNAL(returnPressed()),SLOT(slotSendedDatagram()));

    QTimer *peerTimer = new QTimer(this);
    peerTimer->setInterval(500);
    peerTimer->start();
    connect(peerTimer, SIGNAL(timeout()), SLOT(SendPeer()));


    for(int i = 0;i< 255 ; ++i){
        QListWidgetItem* item = new QListWidgetItem;
        ui->listWidget->addItem(item);
    }

    QTimer *hostTimer = new QTimer(this);
    hostTimer->setInterval(500);
    hostTimer->start();
    connect(hostTimer, SIGNAL(timeout()),SLOT(ShowHost()));

}

//Деструктор - отправляем всем сообщение когда происходит закрытие программы
MainWindow::~MainWindow()
{
    delete ui;
    QByteArray ba;
    QString str("Всем покеда!");
    ba = str.toUtf8();
    offline_udp->writeDatagram(ba.data(), ba.size(), QHostAddress::Broadcast, 9999);
    ui->textEdit->append(str);
}

//Функция для приема сообщения
void MainWindow::slotGetDatagrams()
{
    QByteArray baDatagram;
    QHostAddress adress;

    do{
        baDatagram.resize(m_pudp->pendingDatagramSize());
        m_pudp->readDatagram(baDatagram.data(), baDatagram.size(), &adress);
    }while(m_pudp->hasPendingDatagrams());

    QString text(baDatagram);

    ui->textEdit->append(adress.toString().remove(0,7) + " " + text);

}

//Функция для отправки сообщения
void MainWindow::slotSendedDatagram()
{
    QDateTime dt = QDateTime::currentDateTime();
    QString TextName = ui->lineEdit_name->text();
    QString Text = ui->lineEdit_text->text();
    QByteArray baDatagram(TextName.toUtf8() + " : " + Text.toUtf8());

    m_pudp->writeDatagram(baDatagram.data(), baDatagram.size(), QHostAddress::Broadcast, ui->spinBox->value());
    //ui->textEdit->append(Text);
}

//Функция для отправки другим пользователям статуса онлайн
void MainWindow::SendPeer()
{
    QByteArray ba;
    ba = ui->lineEdit_name->text().toUtf8();
    m_pudp->writeDatagram(ba.data(), ba.size(), QHostAddress::Broadcast, 6500);

}

//Функция для нахождения онлайн пользователей
void MainWindow::ProcessPeer()
{
    QHostAddress hostIp;
    QByteArray baDatagram;
    quint16 hostport;
    do{
        baDatagram.resize(peer_udp->pendingDatagramSize());
        peer_udp->readDatagram(baDatagram.data(), baDatagram.size(), &hostIp, &hostport);
    }while(peer_udp->hasPendingDatagrams());

    QString hostName(baDatagram);

    if(!map.contains(hostIp.toString()))
    {
        map.insert(hostIp.toString(), hostName);
    }
    else
    {
        map[hostIp.toString()] = hostName;
    }

}

//Функция для обработки оффлайн пользователей
void MainWindow::ProcessOffline()
{
    QHostAddress hostIp;
    QByteArray baDatagram;
    quint16 hostport;
    do{
        baDatagram.resize(offline_udp->pendingDatagramSize());
        offline_udp->readDatagram(baDatagram.data(), baDatagram.size(), &hostIp, &hostport);
    }while(offline_udp->hasPendingDatagrams());

    QString text(baDatagram);
    ui->textEdit->append(hostIp.toString().remove(0,7) + " " + text);

    QString hostName(baDatagram);
    map.remove(hostIp.toString());

}

//Функция для вывода онлайн пользователей
void MainWindow::ShowHost()
{
    for(int i = 0;i < 255 ; i++)
    {
        ui->listWidget->item(i)->setText(" ");
    }
    int itemNumber = 0;
    QMap <QString, QString>::iterator it = map.begin();
    for(it; it != map.end(); ++it)
    {
        ui->listWidget->item(itemNumber)->setText(it.value());
        itemNumber++;
    }

}



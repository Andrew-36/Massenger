#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QUdpSocket>
#include <QMap>

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT
    QMap <QString, QString> map;
    QUdpSocket* m_pudp;
    QUdpSocket* offline_udp;
    QUdpSocket* peer_udp;


public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();

public slots:
    void slotGetDatagrams();
    void slotSendedDatagram();

    void ProcessPeer();
    void ProcessOffline();

    void SendPeer();

    void ShowHost();

private:
    Ui::MainWindow *ui;
};


#endif // MAINWINDOW_H

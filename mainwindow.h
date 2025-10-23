#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QTimer>
#include <QFileDialog>
#include <QMainWindow>
#include <QDial>
#include <QLCDNumber>
#include <QObject>
#include <QDebug>
#include <QStyleFactory>
#include <QMessageBox>
#include <QtGlobal>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;

public slots:
    //Botones------------------------------------------------------------
    void finalizar();
    void reiniciar();
    void verificar();
    void restablecer_color();

    //Tanques------------------------------------------------------------
    void capacidad_tanque_principal(const QString &texto);
    void capacidad_tanque_1(const QString &texto);
    void capacidad_tanque_2(const QString &texto);

    //Diales------------------------------------------------------------
    void establecer_maximo_caudal_1(const QString &texto);
    void establecer_maximo_caudal_2(const QString &texto);
    void establecer_maximo_caudal_3(const QString &texto);
    void establecer_maximo_caudal_4(const QString &texto);
    void valor_caudal_1(int valor);
    void valor_caudal_2(int valor);
    void valor_caudal_3(int valor);
    void valor_caudal_4(int valor);

    void control_tanques_diales();
private:
    QTimer timer;
    QTimer timer_color;
    double cap_tanque_p = 0;
    double cap_tanque_1 = 0;
    double cap_tanque_2 = 0;
};
#endif // MAINWINDOW_H

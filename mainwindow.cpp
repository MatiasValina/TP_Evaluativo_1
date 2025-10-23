#include "mainwindow.h"
#include "ui_mainwindow.h"


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    QApplication::setStyle(QStyleFactory::create("Fusion"));
    timer.start(1000);

    //Botones------------------------------------------------------------
    connect(ui->boton_finalizar, SIGNAL(clicked(bool)), this, SLOT(finalizar()));
    connect(ui->boton_reiniciar, SIGNAL(clicked(bool)), this, SLOT(reiniciar()));
    connect(ui->boton_verificar, SIGNAL(clicked(bool)), this, SLOT(verificar()));
    connect(&timer_color, SIGNAL(timeout()), this, SLOT(restablecer_color()));

    //Diales------------------------------------------------------------
    connect(ui->caudal1_max, SIGNAL(textEdited(QString)), this, SLOT(establecer_maximo_caudal_1(QString)));
    connect(ui->caudal2_max, SIGNAL(textEdited(QString)), this, SLOT(establecer_maximo_caudal_2(QString)));
    connect(ui->caudal3_max, SIGNAL(textEdited(QString)), this, SLOT(establecer_maximo_caudal_3(QString)));
    connect(ui->caudal4_max, SIGNAL(textEdited(QString)), this, SLOT(establecer_maximo_caudal_4(QString)));
    ui->caudal1_salida->display(ui->valvula1->value());
    connect(ui->valvula1, SIGNAL(valueChanged(int)), this, SLOT(valor_caudal_1(int)));
    ui->caudal2_salida->display(ui->valvula2->value());
    connect(ui->valvula2, SIGNAL(valueChanged(int)), this, SLOT(valor_caudal_2(int)));
    ui->caudal3_salida->display(ui->valvula3->value());
    connect(ui->valvula3, SIGNAL(valueChanged(int)), this, SLOT(valor_caudal_3(int)));
    ui->caudal4_salida->display(ui->valvula4->value());
    connect(ui->valvula4, SIGNAL(valueChanged(int)), this, SLOT(valor_caudal_4(int)));

    //Tanques------------------------------------------------------------
    connect(ui->capacidad_tp, SIGNAL(textEdited(QString)), this, SLOT(capacidad_tanque_principal(QString)));
    connect(ui->capacidad_t1, SIGNAL(textEdited(QString)), this, SLOT(capacidad_tanque_1(QString)));
    connect(ui->capacidad_t2, SIGNAL(textEdited(QString)), this, SLOT(capacidad_tanque_2(QString)));

    connect(&timer, SIGNAL(timeout()), this, SLOT(control_tanques_diales()));
}

MainWindow::~MainWindow()
{
    delete ui;
}

//Botones------------------------------------------------------------
void MainWindow::finalizar()
{
    qDebug() << "CERRANDO PROGRAMA";
    abort();
}
void MainWindow::reiniciar()
{
    qDebug() << "REINICIANDO VALORES";
    ui->tanquep->setMaximum(0);
    ui->tanque1->setMaximum(0);
    ui->tanque2->setMaximum(0);
    cap_tanque_p = 0;
    cap_tanque_1 = 0;
    cap_tanque_2 = 0;
    ui->capacidad_tp->setText(QString::number(0));
    ui->capacidad_t1->setText(QString::number(0));
    ui->capacidad_t2->setText(QString::number(0));
    ui->valvula1->setValue(0);
    ui->valvula2->setValue(0);
    ui->valvula3->setValue(0);
    ui->valvula4->setValue(0);
    ui->valvula1->setMaximum(0);
    ui->valvula2->setMaximum(0);
    ui->valvula3->setMaximum(0);
    ui->valvula4->setMaximum(0);
    ui->caudal1_max->setText(QString::number(0));
    ui->caudal2_max->setText(QString::number(0));
    ui->caudal3_max->setText(QString::number(0));
    ui->caudal4_max->setText(QString::number(0));
}
void MainWindow::verificar()
{
    qDebug() << "VERIFICANDO DATOS";
    int xd = 0;
    QString texto1 = ui->caudal1_max->text().trimmed();
    if(texto1.isEmpty() || texto1 == "0")
    {
        ui->caudal1_max->setStyleSheet("QLineEdit { background-color: red; color: white; border: 2px solid darkred; }");
        timer_color.start(5000);
        xd++;
    }
    QString texto2 = ui->caudal2_max->text().trimmed();
    if(texto1.isEmpty() || texto2 == "0")
    {
        ui->caudal2_max->setStyleSheet("QLineEdit { background-color: red; color: white; border: 2px solid darkred; }");
        timer_color.start(5000);
        xd++;
    }
    QString texto3 = ui->caudal3_max->text().trimmed();
    if(texto3.isEmpty() || texto3 == "0")
    {
        ui->caudal3_max->setStyleSheet("QLineEdit { background-color: red; color: white; border: 2px solid darkred; }");
        timer_color.start(5000);
        xd++;
    }
    QString texto4 = ui->caudal4_max->text().trimmed();
    if(texto4.isEmpty() || texto4 == "0")
    {
        ui->caudal4_max->setStyleSheet("QLineEdit { background-color: red; color: white; border: 2px solid darkred; }");
        timer_color.start(5000);
        xd++;
    }
    QString texto5 = ui->capacidad_tp->text().trimmed();
    if(texto5.isEmpty() || texto5 == "0")
    {
        ui->capacidad_tp->setStyleSheet("QLineEdit { background-color: red; color: white; border: 2px solid darkred; }");
        timer_color.start(5000);
        xd++;
    }
    QString texto6 = ui->capacidad_t1->text().trimmed();
    if(texto6.isEmpty() || texto6 == "0")
    {
        ui->capacidad_t1->setStyleSheet("QLineEdit { background-color: red; color: white; border: 2px solid darkred; }");
        timer_color.start(5000);
        xd++;
    }
    QString texto7 = ui->capacidad_t2->text().trimmed();
    if(texto7.isEmpty() || texto7 == "0")
    {
        ui->capacidad_t2->setStyleSheet("QLineEdit { background-color: red; color: white; border: 2px solid darkred; }");
        timer_color.start(5000);
        xd++;
    }
    if(xd == 0)
    {
        QMessageBox::information(this, tr("Verificación de datos"), tr("    Todo bien :D    "));
    }
}
void MainWindow::restablecer_color()
{
    ui->caudal1_max->setStyleSheet("");
    ui->caudal2_max->setStyleSheet("");
    ui->caudal3_max->setStyleSheet("");
    ui->caudal4_max->setStyleSheet("");
    ui->capacidad_tp->setStyleSheet("");
    ui->capacidad_t1->setStyleSheet("");
    ui->capacidad_t2->setStyleSheet("");
    timer_color.stop();
}

//Tanques------------------------------------------------------------
void MainWindow::capacidad_tanque_principal(const QString &texto)
{
    bool Cmax;
    int nuevo_Cmax = texto.toInt(&Cmax);
    if(Cmax)
    {
        if (Cmax && nuevo_Cmax > ui->tanquep->minimum())
        {
            ui->tanquep->setMaximum(nuevo_Cmax);
            qDebug() << "Capacidad del tanque principal actualizado a:" << nuevo_Cmax;
        }else
        {
            QMessageBox::warning(this, tr("Valor No Permitido"), tr("La capacidad del tanque debe ser un número entero mayor a cero"));
        }
    }else
    {
        if (!texto.isEmpty())
        {
            QMessageBox::warning(this, tr("Valor No Permitido"), tr("La capacidad del tanque debe ser un número entero mayor a cero"));
            ui->capacidad_tp->setText(QString::number(ui->tanquep->maximum()));
        }
    }
}
void MainWindow::capacidad_tanque_1(const QString &texto)
{
    bool Cmax;
    int nuevo_Cmax = texto.toInt(&Cmax);
    if(Cmax)
    {
        if (Cmax && nuevo_Cmax > ui->tanque1->minimum())
        {
            ui->tanque1->setMaximum(nuevo_Cmax);
            qDebug() << "Capacidad del tanque 1 actualizado a:" << nuevo_Cmax;
        }else
        {
            QMessageBox::warning(this, tr("Valor No Permitido"), tr("La capacidad del tanque debe ser un número entero mayor a cero"));
        }
    }else
    {
        if (!texto.isEmpty())
        {
            QMessageBox::warning(this, tr("Valor No Permitido"), tr("La capacidad del tanque debe ser un número entero mayor a cero"));
            ui->capacidad_t1->setText(QString::number(ui->tanque1->maximum()));
        }
    }
}
void MainWindow::capacidad_tanque_2(const QString &texto)
{
    bool Cmax;
    int nuevo_Cmax = texto.toInt(&Cmax);
    if(Cmax)
    {
        if (Cmax && nuevo_Cmax > ui->tanque2->minimum())
        {
            ui->tanque2->setMaximum(nuevo_Cmax);
            qDebug() << "Capacidad del tanque principal actualizado a:" << nuevo_Cmax;
        }else
        {
            QMessageBox::warning(this, tr("Valor No Permitido"), tr("La capacidad del tanque debe ser un número entero mayor a cero"));
        }
    }else
    {
        if (!texto.isEmpty())
        {
            QMessageBox::warning(this, tr("Valor No Permitido"), tr("La capacidad del tanque debe ser un número entero mayor a cero"));
            ui->capacidad_t2->setText(QString::number(ui->tanque2->maximum()));
        }
    }
}

//Diales------------------------------------------------------------
void MainWindow::establecer_maximo_caudal_1(const QString &texto)
{
    bool Qmax;
    int nuevo_Qmax = texto.toInt(&Qmax);
    if(Qmax)
    {
        if (Qmax && nuevo_Qmax > ui->valvula1->minimum())
        {
            ui->valvula1->setMaximum(nuevo_Qmax);
            qDebug() << "Máximo de la Válvula 1 actualizado a:" << nuevo_Qmax;
        }else
        {
            QMessageBox::warning(this, tr("Valor No Permitido"), tr("El caudal máximo debe ser un número entero mayor a cero"));
        }
    }else
    {
        if (!texto.isEmpty())
        {
            QMessageBox::warning(this, tr("Valor No Permitido"), tr("El caudal máximo debe ser un número entero mayor a cero"));
            ui->caudal1_max->setText(QString::number(ui->valvula1->maximum()));
        }
    }
}
void MainWindow::establecer_maximo_caudal_2(const QString &texto)
{
    bool Qmax;
    int nuevo_Qmax = texto.toInt(&Qmax);
    if(Qmax)
    {
        if (Qmax && nuevo_Qmax > ui->valvula2->minimum())
        {
            ui->valvula2->setMaximum(nuevo_Qmax);
            qDebug() << "Máximo de la Válvula 2 actualizado a:" << nuevo_Qmax;
        }else
        {
            QMessageBox::warning(this, tr("Valor No Permitido"), tr("El caudal máximo debe ser un número entero mayor a cero"));
        }
    }else
    {
        if (!texto.isEmpty())
        {
            QMessageBox::warning(this, tr("Valor No Permitido"), tr("El caudal máximo debe ser un número entero mayor a cero"));
            ui->caudal2_max->setText(QString::number(ui->valvula2->maximum()));
        }
    }
}
void MainWindow::establecer_maximo_caudal_3(const QString &texto)
{
    bool Qmax;
    int nuevo_Qmax = texto.toInt(&Qmax);
    if(Qmax)
    {
        if (Qmax && nuevo_Qmax > ui->valvula3->minimum())
        {
            ui->valvula3->setMaximum(nuevo_Qmax);
            qDebug() << "Máximo de la Válvula 3 actualizado a:" << nuevo_Qmax;
        }else
        {
            QMessageBox::warning(this, tr("Valor No Permitido"), tr("El caudal máximo debe ser un número entero mayor a cero"));
        }
    }else
    {
        if (!texto.isEmpty())
        {
            QMessageBox::warning(this, tr("Valor No Permitido"), tr("El caudal máximo debe ser un número entero mayor a cero"));
            ui->caudal3_max->setText(QString::number(ui->valvula3->maximum()));
        }
    }
}
void MainWindow::establecer_maximo_caudal_4(const QString &texto)
{
    bool Qmax;
    int nuevo_Qmax = texto.toInt(&Qmax);
    if(Qmax)
    {
        if (Qmax && nuevo_Qmax > ui->valvula4->minimum())
        {
            ui->valvula4->setMaximum(nuevo_Qmax);
            qDebug() << "Máximo de la Válvula 4 actualizado a:" << nuevo_Qmax;
        }else
        {
            QMessageBox::warning(this, tr("Valor No Permitido"), tr("El caudal máximo debe ser un número entero mayor a cero"));
        }
    }else
    {
        if (!texto.isEmpty())
        {
            QMessageBox::warning(this, tr("Valor No Permitido"), tr("El caudal máximo debe ser un número entero mayor a cero"));
            ui->caudal4_max->setText(QString::number(ui->valvula4->maximum()));
        }
    }
}
void MainWindow::valor_caudal_1(int valor)
{
    ui->caudal1_salida->display(valor);
}
void MainWindow::valor_caudal_2(int valor)
{
    ui->caudal2_salida->display(valor);
}
void MainWindow::valor_caudal_3(int valor)
{
    ui->caudal3_salida->display(valor);
}
void MainWindow::valor_caudal_4(int valor)
{
    ui->caudal4_salida->display(valor);
}

void MainWindow::control_tanques_diales()
{
    double Q1 = ui->valvula1->value()/3600.0; //Caudal de entrada a Tanque Principal
    double Q2 = ui->valvula2->value()/3600.0; //Caudal de salida de Tanque Principal
    double Q3 = ui->valvula3->value()/3600.0; //Caudal de salida de Tanque 1
    double Q4 = ui->valvula4->value()/3600.0; //Caudal de salida de Tanque 2
    bool T1_cerrado = ui->cerrar_t1->isChecked();
    bool T2_cerrado = ui->cerrar_t2->isChecked();
    double max_tanque_p = ui->tanquep->maximum(); //Capacidad mx de Tanque Principal
    double min_tanque_p = ui->tanquep->minimum();
    double max_tanque_1 = ui->tanque1->maximum(); //Capacidad max de Tanque 1
    double min_tanque_1 = ui->tanque1->minimum();
    double max_tanque_2 = ui->tanque2->maximum(); //Capacidad max de Tanque 2
    double min_tanque_2 = ui->tanque2->minimum();
    double Q_salida_TP = 0.0; //Caudal que sale del Tanque Principal
    double Q_entrada_T1 = 0.0; //Caudal que entra al Tanque 1
    double Q_entrada_T2 = 0.0; //Caudal que entra al Tanque 2
    //Ingreso variables de maximo, minimo de llenado de los tanques y si estan llenos
    const double UMBRAL_95_tp = max_tanque_p * 0.95;
    const double UMBRAL_10_tp = max_tanque_p * 0.10;
    const double UMBRAL_95_t1 = max_tanque_1 * 0.95;
    const double UMBRAL_10_t1 = max_tanque_1 * 0.10;
    const double UMBRAL_95_t2 = max_tanque_2 * 0.95;
    const double UMBRAL_10_t2 = max_tanque_2 * 0.10;
    bool T1_lleno = (cap_tanque_1 >= UMBRAL_95_t1);
    bool T2_lleno = (cap_tanque_2 >= UMBRAL_95_t2);
    //Los tanques pueden recibir caudal si no estan cerrados y si no estan llenos
    bool T1_puede_recibir = !T1_cerrado && !T1_lleno;
    bool T2_puede_recibir = !T2_cerrado && !T2_lleno;

    if(T1_puede_recibir && T2_puede_recibir) //T1 y T2 abiertos
    {
        Q_salida_TP = Q2;
        Q_entrada_T1 = Q2 / 2.0;
        Q_entrada_T2 = Q2 / 2.0;
    }else if(T1_puede_recibir) //T1 abierto y T2 cerrado
    {
        Q_salida_TP = Q2;
        Q_entrada_T1 = Q2;
        Q_entrada_T2 = 0.0;
    }else if(T2_puede_recibir) //T2 abierto y T1 cerrado
    {
        Q_salida_TP = Q2;
        Q_entrada_T1 = 0.0;
        Q_entrada_T2 = Q2;
    }else if(!T1_puede_recibir && !T2_puede_recibir) //T1 y T2 cerrados
    {
        Q_salida_TP = 0.0;
        Q_entrada_T1 = 0.0;
        Q_entrada_T2 = 0.0;
    }

    double delta_tp = Q1 - Q_salida_TP; //Tanque Principal
    cap_tanque_p = cap_tanque_p + delta_tp;
    cap_tanque_p = qBound(min_tanque_p, cap_tanque_p, max_tanque_p);
    double delta_t1 = Q_entrada_T1 - Q3; //Tanque 1
    cap_tanque_1 = cap_tanque_1 + delta_t1;
    cap_tanque_1 = qBound(min_tanque_1, cap_tanque_1, max_tanque_1);
    double delta_t2 = Q_entrada_T2 - Q4; //Tanque 2
    cap_tanque_2 = cap_tanque_2 + delta_t2;
    cap_tanque_2 = qBound(min_tanque_2, cap_tanque_2, max_tanque_2);

    //Tanque principal
    if(cap_tanque_p >= UMBRAL_95_tp) // Nivel alto
    {
        ui->valvula1->setEnabled(false);
        ui->valvula1->setValue(0);
        //QMessageBox::warning(this, tr("Alerta de Nivel"), tr("Tanque principal casi lleno se cerro la entrada."));
    }else
    {
        ui->valvula1->setEnabled(true);
    }
    if(cap_tanque_p <= UMBRAL_10_tp) // Nivel bajo
    {
        ui->valvula2->setEnabled(false);
        ui->valvula2->setValue(0);
    }else
    {
        ui->valvula2->setEnabled(true);
    }
    //Tanque 1
    if(cap_tanque_1 >= UMBRAL_95_t1) //Si el tanque esta por encima del 95% se cierra la entrada al tanque
    {
        ui->cerrar_t1->setChecked(true);
        ui->cerrar_t1->setEnabled(false);
        //QMessageBox::warning(this, tr("Alerta de Nivel"), tr("Tanque 1 casi lleno se cerro la entrada."));
    }else if(cap_tanque_1 < UMBRAL_95_t1 && !ui->cerrar_t1->isEnabled())
    {
        ui->cerrar_t1->setEnabled(true);
    }
    if(cap_tanque_1 <= UMBRAL_10_t1) //Si el tanque esta por debajo del 10% se cierra la valvula de salida
    {
        ui->valvula3->setEnabled(false);
        ui->valvula3->setValue(0);
    }else
    {
        ui->valvula3->setEnabled(true);
    }
    //Tanque 2
    if(cap_tanque_2 >= UMBRAL_95_t2) //Si el tanque esta por encima del 95% se cierra la entrada al tanque
    {
        ui->cerrar_t2->setChecked(true);
        ui->cerrar_t2->setEnabled(false);
        //QMessageBox::warning(this, tr("Alerta de Nivel"), tr("Tanque 2 casi lleno se cerro la entrada."));
    }else if(cap_tanque_2 < UMBRAL_95_t2 && !ui->cerrar_t2->isEnabled())
    {
        ui->cerrar_t2->setEnabled(true);
    }
    if(cap_tanque_2 <= UMBRAL_10_t2) //Si el tanque esta por debajo del 10% se cierra la valvula de salida
    {
        ui->valvula4->setEnabled(false);
        ui->valvula4->setValue(0);
    }else
    {
        ui->valvula4->setEnabled(true);
    }

    ui->tanquep->setValue(qRound(cap_tanque_p));
    ui->tanque1->setValue(qRound(cap_tanque_1));
    ui->tanque2->setValue(qRound(cap_tanque_2));

    qDebug() << "Nivel Tanque p actualizado a: " << cap_tanque_p;
    qDebug() << "Nivel Tanque 1 actualizado a: " << cap_tanque_1;
    qDebug() << "Nivel Tanque 2 actualizado a: " << cap_tanque_2;
}

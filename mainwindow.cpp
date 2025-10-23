#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    timer.start(1000);

    connect(&timer, SIGNAL(timeout()),this,SLOT(ActTank()));
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::ActTank(){
    QString aux;
    //Capacidad de tanques:
    aux=ui->maincapacity->text();
    double maincapacity=aux.toInt();
    ui->maintank->setMaximum(maincapacity);

    aux=ui->sub1capacity->text();
    double sub1capacity=aux.toInt();
    ui->sub1tank->setMaximum(sub1capacity);

    aux=ui->sub2capacity->text();
    double sub2capacity=aux.toInt();
    ui->sub2tank->setMaximum(sub2capacity);

    //Caudales maximos:
    aux=ui->mainmaxdialin->text();
    double mainmaxcin=aux.toDouble()/100;
    aux=ui->mainmaxdialout->text();
    double mainmaxcout=aux.toDouble()/100;

    aux=ui->sub1maxdialout->text();
    double sub1maxcout=aux.toDouble()/100;
    aux=ui->sub2maxdialout->text();
    double sub2maxcout=aux.toDouble()/100;

    //Tanque Ppal:
    double maincin=(ui->maindialin->value());
    ui->mainlcdin->display(maincin*mainmaxcin);

    double maincout=ui->maindialout->value();
    ui->mainlcdout->display(maincout*mainmaxcout);

    double main_level=ui->maintank->value();

    //Subtanque1:
    double sub1cout=ui->sub1dialout->value();
    ui->sub1lcdout->display(sub1cout*sub1maxcout);

    double sub1_level=ui->sub1tank->value();

    //Subtanque2:

    double sub2cout=ui->sub2lcdout->value();
    ui->sub2lcdout->display(sub2cout*sub2maxcout);

    double sub2_level=ui->sub2tank->value();


    //Estado de dial de entrada ppal:

    if(ui->maintank->value()>(maincapacity*0.9)){
        ui->maindialin->setValue(0);
        ui->maindialin->setEnabled(false);
    }else{
        ui->maindialin->setEnabled(true);
    }



    //Estado del dial de salida ppal y distribucion de caudal:
    double k1=0,k2=0;

    if(main_level<(maincapacity*0.1)){
        ui->maindialout->setValue(0);
        ui->maindialout->setEnabled(false);
        k1=0;
        k2=0;
    }else{
        if(ui->sub1check->isChecked() && sub1_level<(sub1capacity*0.9)){
            k1=1;
        }else{
            k1=0;
        }

        if(ui->sub2check->isChecked() && sub2_level<(sub2capacity*0.9)){
            k2=1;
        }else{
            k2=0;
        }

        if(k1==1 && k2==1){
            ui->maindialout->setEnabled(true);
            k1=0.5;
            k2=0.5;
        }else if((k1==1 && k2==0) || (k1==0 && k2==1)){
            ui->maindialout->setEnabled(true);
        } else {
            ui->maindialout->setValue(0);
            ui->maindialout->setEnabled(false);
        }
    }

    //Estado de dial de salida 1:

    if(ui->sub1tank->value()<(sub1capacity*0.1)){
        ui->sub1dialout->setValue(0);
        ui->sub1dialout->setEnabled(false);
    }else{
        ui->sub1dialout->setEnabled(true);
    }

    //Estado de dial de salida 2:

    if(ui->sub2tank->value()<(sub2capacity*0.1)){
        ui->sub2dialout->setValue(0);
        ui->sub2dialout->setEnabled(false);
    }else{
        ui->sub2dialout->setEnabled(true);
    }

    //Seteo de tanques:

    ui->maintank->setValue(main_level+(maincin*mainmaxcin/(2*3600))-(maincout*mainmaxcout/(2*3600))); //el dos es una correcion q realizo dado q mi timer trabaja a 500 milisegundos y no a 1000
    ui->sub1tank->setValue(sub1_level+(k1*maincout*mainmaxcout/(2*3600))-(sub1cout*sub1maxcout/(2*3600)));
    ui->sub2tank->setValue(sub2_level+(k2*maincout*mainmaxcout/(2*3600))-(sub2cout*sub2maxcout/(2*3600)));
}




#include "patienteditview.h"
#include "ui_patienteditview.h"
#include <QSqlTableModel>
#include "idatabase.h"

PatientEditView::PatientEditView(QWidget *parent,int index)
    : QWidget(parent)
    , ui(new Ui::PatientEditView)
{
    ui->setupUi(this);
    dataMapper = new QDataWidgetMapper();
    QSqlTableModel *tabModel = IDatabase::getInstance().patientTabModel;
    dataMapper->setModel(IDatabase::getInstance().patientTabModel);
    dataMapper->setSubmitPolicy(QDataWidgetMapper::AutoSubmit);

    dataMapper->addMapping(ui->IDEdit, tabModel->fieldIndex("ID"));
    dataMapper->addMapping(ui->nameEdit, tabModel->fieldIndex("NAME"));
    dataMapper->addMapping(ui->creditEdit, tabModel->fieldIndex("ID_CARD"));
    dataMapper->addMapping(ui->heightEdit, tabModel->fieldIndex("HEIGHT"));
    dataMapper->addMapping(ui->heavyEdit, tabModel->fieldIndex("WEIGHT"));
    dataMapper->addMapping(ui->phoneEdit, tabModel->fieldIndex("MOBILEPHONE"));
    dataMapper->addMapping(ui->dateEdit, tabModel->fieldIndex("DOB"));
    dataMapper->addMapping(ui->sexEdit, tabModel->fieldIndex("SEX"));
    dataMapper->addMapping(ui->createtimeEdit, tabModel->fieldIndex("CREATEDTIMESTAMP"));

    dataMapper->setCurrentIndex(index);
}

PatientEditView::~PatientEditView()
{
    delete ui;
}

void PatientEditView::on_btsave_clicked()
{
    IDatabase::getInstance().submitPatientEdit();
    emit goPreviousView();
}


void PatientEditView::on_btconceal_clicked()
{
    IDatabase::getInstance().revertPatientEdit();
    emit goPreviousView();
}


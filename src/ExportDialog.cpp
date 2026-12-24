#include <QFileDialog>
#include <QMessageBox>
#include <fstream>
#include "ExportDialog.h"
#include "ui_exportdialog.h"
#include "mainwindow.h"
#include "Log.h"
#include "Settings.h"

ExportDialog::ExportDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::ExportDialog)
{
    ui->setupUi(this);

    g_mainWindow->tasks(m_tasks);

    int resultCount = 0;

    for (int i = 0; i < (int)m_tasks.size(); i++) {

        TestTask* task = m_tasks[i];
        for (int k = 0; k < task->reportCount(); k++) {
            QStringList list = task->resultAsStringList(k);

            ui->textBrowser->append("-------------------");

            foreach(QString s, list) {
                ui->textBrowser->append(s);
            }

            resultCount++;
        }
    }

    if ( resultCount < 1 ){
        ui->saveFileButton->setEnabled(false);
    }
}

ExportDialog::~ExportDialog()
{
    delete ui;
}

QString ExportDialog::getSaveFilename()
{
    QString dir;

    if ( g_lastUsedSaveFileDirectory.length() != 0 )
        dir = g_lastUsedSaveFileDirectory;
    else if ( g_lastUsedOpenFileDirectory.length() != 0 )
        dir = g_lastUsedOpenFileDirectory;
    else
        dir = QApplication::applicationDirPath();
    dir += QString::fromUtf8("/") + QString::fromUtf8("thrustTestReport.json");

    QString filename = QFileDialog::getSaveFileName(g_mainWindow, tr("Save results"),
                                dir,
                                tr("JSON files (*.json);;All files(*)"));
    return filename;
}

void ExportDialog::on_saveFileButton_clicked()
{
    /*Json::FastWriter writer;
    QString str = QString::fromUtf8( writer.write(arrayValue).c_str() );

    g_log.log(LL_DEBUG, str);*/

    QString filename = getSaveFilename();

    if ( filename.length() == 0 ) {
        g_log.log(LL_ERROR, "Couldn't figure out which directory to save to");
        return;
    }

    QFileInfo fi(filename);
    g_lastUsedSaveFileDirectory = fi.path();
    writeSettings();

    string utf8String = convertQStringToUTF8String( filename );

    std::ofstream ofs;
    ofs.open(utf8String.c_str(), std::ios::out);
    if (!ofs) {
        QString errorMsg = QObject::tr("Could not open file '%1' for writing.").arg(filename);
        g_log.log(LL_ERROR, errorMsg);
        QMessageBox msgBox(QMessageBox::Critical, QString::fromUtf8("File problem"), errorMsg, QMessageBox::Ok, g_mainWindow );
        msgBox.exec();
        return;
    }

    Json::Value arrayValue(Json::arrayValue);

    for (int i = 0; i < (int)m_tasks.size(); i++) {
        TestTask* task = m_tasks[i];
        task->allResultsAsJSON(arrayValue);
    }

    Json::StyledStreamWriter writer("  ");
    writer.write( ofs, arrayValue );

    ofs.close();
}

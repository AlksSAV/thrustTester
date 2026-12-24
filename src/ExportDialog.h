#ifndef EXPORTDIALOG_H
#define EXPORTDIALOG_H

#include <vector>
#include <QDialog>
#include "TestTask.h"

namespace Ui {
class ExportDialog;
}

class ExportDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ExportDialog(QWidget *parent = 0);
    ~ExportDialog();

    QString getSaveFilename();

private slots:
    void on_saveFileButton_clicked();

private:
    Ui::ExportDialog *ui;

    std::vector<TestTask*> m_tasks;
};

#endif // EXPORTDIALOG_H

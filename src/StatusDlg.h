#pragma once

#include <QDialog>
#include <QPushButton>
#include <QProcess>
#include <QTextEdit>

class StatusDlg : public QDialog
{
    Q_OBJECT
public:
    StatusDlg(QWidget* parent = nullptr);
    ~StatusDlg();

    void run(const QString& path_to_script);

private:
    QPushButton* m_bRunOpenFOAM;
    QPushButton* m_bClose;

    QProcess* m_process;
    QTextEdit* m_outputTextEdit;

    void setupConnects();
    void resetProcess();

private slots:
    void onReadyReadStandardOutput();
    void onProcessFinished(int exitCode, QProcess::ExitStatus exitStatus);

signals:
    void openFoam();
};
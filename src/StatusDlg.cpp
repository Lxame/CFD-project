#include "StatusDlg.h"
#include "utils.h"

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QProgressBar>
#include <QByteArray>

#include <QDebug>

StatusDlg::StatusDlg(QWidget* parent) : QDialog(parent), m_process(nullptr)
{
    setWindowTitle(tr("Status"));

    m_bRunOpenFOAM = new QPushButton("OpenFOAM");
    m_bClose       = new QPushButton(tr("Close"));

    m_bRunOpenFOAM->setFixedSize(g_button_size);
    m_bRunOpenFOAM->setDisabled(true);
    m_bRunOpenFOAM->clearFocus();
    m_bClose->setFixedSize(g_button_size);
    
    QHBoxLayout* buttons = new QHBoxLayout();
    buttons->addStretch();
    buttons->addWidget(m_bRunOpenFOAM);
    buttons->addWidget(m_bClose);

    m_outputTextEdit = new QTextEdit();
    m_outputTextEdit->setReadOnly(true);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addWidget(m_outputTextEdit);
    layout->addLayout(buttons);

    adjustSize();
    setMinimumSize(size());

    setupConnects();
}

StatusDlg::~StatusDlg()
{
}

void StatusDlg::setupConnects()
{
    connect(m_bRunOpenFOAM, &QPushButton::clicked, this, [=]()
    {
        resetProcess();
        accept();
        emit openFoam();
    });
    connect(m_bClose, &QPushButton::clicked, this, [=]()
    {
        resetProcess();
        reject();
    });
}

void StatusDlg::resetProcess()
{
    // TODO: возможно не совсем корректно
    if (m_process && m_process->state() != QProcess::NotRunning)
    {
        m_process->terminate();
        m_process = nullptr;
    }
}

void StatusDlg::run(const QString& path_to_script)
{
    m_outputTextEdit->clear();
    m_bRunOpenFOAM->setDisabled(true);
    resetProcess();
    m_process = new QProcess(this);
    connect(m_process, &QProcess::readyReadStandardOutput, this, &StatusDlg::onReadyReadStandardOutput);
    connect(m_process, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished), this, &StatusDlg::onProcessFinished);
    m_process->setProcessChannelMode(QProcess::MergedChannels);
    m_process->start("bash", QStringList() << path_to_script);
}

void StatusDlg::onReadyReadStandardOutput()
{
    QByteArray data = m_process->readAllStandardOutput();
    m_outputTextEdit->append(QString::fromUtf8(data));
}

void StatusDlg::onProcessFinished(int exitCode, QProcess::ExitStatus exitStatus)
{
    if (exitStatus == QProcess::NormalExit && exitCode == 0)
    {
        m_outputTextEdit->append("\n--- Script completed successfully ---");
    }
    else
    {
        m_outputTextEdit->append("\n--- Script failed with code: " + QString::number(exitCode) + " ---");
    }
    m_process->deleteLater();
    m_bRunOpenFOAM->setDisabled(false);
}
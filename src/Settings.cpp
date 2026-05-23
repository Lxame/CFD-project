#include "Settings.h"

#include <QFormLayout>
#include <QFileDialog>
#include <QLabel>

SettingsDlg::SettingsDlg(Settings* settings, QWidget* parent)
: QDialog(parent)
, m_settings(settings)
{
    m_eSalomePath    = new MyLineEdit(m_settings->salomePath);
    m_eSegmentsCount = new MyLineEdit(QString::number(m_settings->segments));

    QFormLayout* formLayout = new QFormLayout();
    formLayout->addRow(tr("Path to SALOME"), m_eSalomePath);
    formLayout->addRow(tr("Segments"), m_eSegmentsCount);
    QPushButton* salome_path_dlg =  new QPushButton("...");
    salome_path_dlg->setFixedWidth(30);
    connect(salome_path_dlg, &QPushButton::clicked, this, &SettingsDlg::openSalomePathDlg);

    QGridLayout* params_layout = new QGridLayout();
    params_layout->addWidget(new QLabel(tr("Path to SALOME")), 0, 0);
    params_layout->addWidget(m_eSalomePath, 0, 1);
    params_layout->addWidget(salome_path_dlg, 0, 2);
    params_layout->addWidget(new QLabel(tr("Segments")), 1, 0);
    params_layout->addWidget(m_eSegmentsCount, 1, 1);

    m_ok = new QPushButton(tr("Применить"));
    m_ok->setFixedSize(g_button_size);
    connect(m_ok, &QPushButton::clicked, this, &QDialog::accept);
    m_cancel = new QPushButton(tr("Отмена"));
    m_cancel->setFixedSize(g_button_size);
    connect(m_cancel, &QPushButton::clicked, this, &QDialog::reject);
    QHBoxLayout* buttons = new QHBoxLayout();
    buttons->addStretch();
    buttons->addWidget(m_ok);
    buttons->addWidget(m_cancel);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addLayout(params_layout);
    layout->addLayout(buttons);

    adjustSize();
    setFixedSize(std::floor(size().width() * 1.5), size().height());
}

SettingsDlg::~SettingsDlg()
{

}

void SettingsDlg::openSalomePathDlg()
{
    QString folderPath = QFileDialog::getExistingDirectory(this, tr("Choose folder"), QDir::homePath(),
                                                           QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks);

    if(!folderPath.isEmpty())
    {
        m_eSalomePath->setText(folderPath);
    }
}
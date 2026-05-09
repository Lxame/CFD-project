#include "Settings.h"

#include <QFormLayout>

SettingsDlg::SettingsDlg(Settings* settings, QWidget* parent)
: QDialog(parent)
, m_settings(settings)
{
    m_eSalomePath = new QLineEdit(m_settings->salomePath);
    QFormLayout* formLayout = new QFormLayout();
    formLayout->addRow(tr("Path to SALOME"), m_eSalomePath);

    m_ok = new QPushButton(tr("Применить"));
    m_cancel = new QPushButton(tr("Отмена"));
    QHBoxLayout* buttons = new QHBoxLayout();
    buttons->addWidget(m_ok);
    buttons->addWidget(m_cancel);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addLayout(formLayout);
    layout->addLayout(buttons);

    adjustSize();
    setMinimumSize(size());
}

SettingsDlg::~SettingsDlg()
{

}
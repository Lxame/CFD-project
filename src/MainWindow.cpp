#include "MainWindow.h"

#include <QVBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QFormLayout>
#include <QValidator>
#include <QMessageBox>

MainWindow::MainWindow() : QWidget()
{
    m_eBigDiametr = new MyLineEdit(QString::number(m_params.BigDiametr));
    m_eMidDiametr = new MyLineEdit(QString::number(m_params.MidDiametr));
    m_eLowDiametr = new MyLineEdit(QString::number(m_params.LowDiametr));
    m_eLength     = new MyLineEdit(QString::number(m_params.Length));
    m_ePreLength  = new MyLineEdit(QString::number(m_params.PreLength));
    m_eUpWidth    = new MyLineEdit(QString::number(m_params.UpWidth));
    m_eAngle      = new MyLineEdit(QString::number(m_params.Angle));

    int width = 100;
    int height = 30;
    QDoubleValidator* dv = new QDoubleValidator(0.1, 10000.0, 3);
    m_edits = {
        m_eBigDiametr, 
        m_eMidDiametr, 
        m_eLowDiametr,
        m_eLength,
        m_ePreLength,
        m_eUpWidth,
        m_eAngle
    };
    for (QLineEdit* e : m_edits) 
    {
        //e->setFixedSize(width, height);
        e->setFixedWidth(width);
        e->setValidator(dv);
    }

    QFormLayout* formLayout = new QFormLayout();
    formLayout->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
    formLayout->setFormAlignment(Qt::AlignLeft | Qt::AlignTop);
    formLayout->addRow("D:", m_eBigDiametr);
    formLayout->addRow("M:", m_eMidDiametr);
    formLayout->addRow("d:", m_eLowDiametr);
    formLayout->addRow("L:", m_eLength);
    formLayout->addRow("l:", m_ePreLength);
    formLayout->addRow("W:", m_eUpWidth);
    formLayout->addRow("A:", m_eAngle);

    m_startBtn    = new QPushButton(tr("Рассчет"));
    m_settingsBtn = new QPushButton(tr("Настройки"));
    m_startBtn->setFixedSize(width, height);
    m_settingsBtn->setFixedSize(width, height);
    m_settings = new Settings();

    QVBoxLayout* buttons = new QVBoxLayout();
    buttons->addLayout(formLayout);
    buttons->addWidget(m_settingsBtn);
    buttons->addWidget(m_startBtn);

    QLabel *imageLabel = new QLabel();
    QPixmap img(":/scheme.png");
    imageLabel->setPixmap(img);

    QHBoxLayout* layout = new QHBoxLayout();
    layout->addLayout(buttons);
    layout->addWidget(imageLabel);

    setLayout(layout);
    adjustSize();
    setMinimumSize(size());

    setupConnects();
}

MainWindow::~MainWindow()
{

}

void MainWindow::setupConnects()
{
    for (MyLineEdit* e : m_edits) 
    {
        connect(e, &MyLineEdit::editingFinished, this, [this, e]()
        {
            if (!e)
            {
                return;
            }
            bool isPressOk = e->isCallOk;
            if (!e->isModified())
            {
                return;
            }
            e->isCallOk = false;
            e->setModified(false);
            bool isOk = false;
            double value = e->text().toDouble(&isOk);
            if (!isOk)
            {
                showErrorMessage(tr("Ошибка ввода"));
                e->setText(QString::number(e->old_value));
                return;
            }
            else if (value <= 0.0 || value > 10000.0)
            {
                showErrorMessage(tr("Значение вне допустимого диапазона"));
                e->setText(QString::number(e->old_value));
                return;
            }
            else
            {
                e->old_value = value;
            }
        });
    }

    connect(m_settingsBtn, &QPushButton::clicked, this, [this]()
    {
        SettingsDlg dlg(m_settings, this);
        dlg.setModal(true);
        dlg.setWindowFlags(Qt::Window | Qt::WindowCloseButtonHint | Qt::MSWindowsFixedSizeDialogHint);
        dlg.setFocus();
        dlg.setWindowTitle(QObject::tr("Настройки"));
        dlg.exec();
    });

    connect(m_startBtn, &QPushButton::clicked, this, [this]()
    {
        writeParams();
        if (!isParamsValid())
        {
            return;
        }
    });
}

void MainWindow::writeParams()
{
    m_params.BigDiametr = m_eBigDiametr->text().toDouble();
    m_params.MidDiametr = m_eMidDiametr->text().toDouble();
    m_params.LowDiametr = m_eLowDiametr->text().toDouble();
    m_params.Length     = m_eLength    ->text().toDouble();
    m_params.PreLength  = m_ePreLength ->text().toDouble();
    m_params.UpWidth    = m_eUpWidth   ->text().toDouble();
    m_params.Angle      = m_eAngle     ->text().toDouble();
}

bool MainWindow::isParamsValid()
{
    // diametrs
    if (m_params.BigDiametr < m_params.MidDiametr ||
        m_params.BigDiametr < m_params.LowDiametr ||
        m_params.MidDiametr < m_params.LowDiametr)
    {
        showErrorMessage(tr("Не верное значение диаметра"));
        return false;
    }

    // angle
    if (m_params.Angle < 1.0 || m_params.Angle > 89.0)
    {
        showErrorMessage(tr("Не верное значение угла"));
        return false;
    }

    // length
    if (m_params.Length < m_params.PreLength)
    {
        showErrorMessage(tr("Не верное значение длиный"));
        return false;
    }

    return true;
}

void MainWindow::showErrorMessage(QString msg)
{
    QMessageBox msgBox(this);
    msgBox.setWindowModality(Qt::WindowModal);
    msgBox.setIcon(QMessageBox::Information);
    msgBox.setWindowTitle(tr("Ошибка"));
    msgBox.setText(msg);
    msgBox.exec();
}
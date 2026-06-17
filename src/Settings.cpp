#include "Settings.h"

#include <QFormLayout>
#include <QFileDialog>
#include <QLabel>
#include <QIntValidator>
#include <QMessageBox>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonValue>

SettingsDlg::SettingsDlg(Settings* settings, QWidget* parent)
: QDialog(parent)
, m_settings(settings)
, m_proj_dir(PROJECT_SOURCE_DIR)
{
    readParamsFromJSON();

    m_eSalomePath    = new MyLineEdit(m_settings->salomePath);
    m_eSegmentsCount = new MyLineEdit(QString::number(m_settings->segments));

    QIntValidator* iv = new QIntValidator(1, 100);
    m_eSegmentsCount->setValidator(iv);

    QPushButton* salome_path_dlg =  new QPushButton("...");
    salome_path_dlg->setFixedWidth(30);
    salome_path_dlg->setFocusPolicy(Qt::NoFocus);
    salome_path_dlg->clearFocus();
    connect(salome_path_dlg, &QPushButton::clicked, this, &SettingsDlg::openSalomePathDlg);

    QGridLayout* params_layout = new QGridLayout();
    params_layout->addWidget(new QLabel(tr("Path to SALOME")), 0, 0);
    params_layout->addWidget(m_eSalomePath, 0, 1);
    params_layout->addWidget(salome_path_dlg, 0, 2);
    params_layout->addWidget(new QLabel(tr("Segments")), 1, 0);
    params_layout->addWidget(m_eSegmentsCount, 1, 1);

    m_ok = new QPushButton(tr("Применить"));
    m_ok->setFocus();
    m_ok->setFixedSize(g_button_size);
    m_cancel = new QPushButton(tr("Отмена"));
    m_cancel->setFixedSize(g_button_size);
    
    QHBoxLayout* buttons = new QHBoxLayout();
    buttons->addStretch();
    buttons->addWidget(m_ok);
    buttons->addWidget(m_cancel);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addLayout(params_layout);
    layout->addLayout(buttons);

    setupConnects();
    adjustSize();
    setFixedSize(std::floor(size().width() * 1.5), size().height());
}

SettingsDlg::~SettingsDlg()
{

}

void SettingsDlg::setupConnects()
{
    // TODO: editingFinished работает только при нажатии 'Enter'
    connect(m_eSegmentsCount, &MyLineEdit::editingFinished, this, [=]()
    {
        if (!m_eSegmentsCount)
        {
            return;
        }
        bool isPressOk = m_eSegmentsCount->isCallOk;
        if (!m_eSegmentsCount->isModified())
        {
            return;
        }
        m_eSegmentsCount->isCallOk = false;
        m_eSegmentsCount->setModified(false);
        bool isOk = false;
        int value = m_eSegmentsCount->text().toInt(&isOk);
        if (!isOk)
        {
            showErrorMessage(tr("Input error"));
            m_eSegmentsCount->setText(QString::number(m_eSegmentsCount->i_old_value));
            return;
        }
        else if (value <= 0 || value > 100)
        {
            showErrorMessage(tr("The value is outside the acceptable range"));
            m_eSegmentsCount->setText(QString::number(m_eSegmentsCount->i_old_value));
            return;
        }
        else
        {
            m_eSegmentsCount->i_old_value = value;
        }
    });

    connect(m_ok, &QPushButton::clicked, this, [=]()
    {
        m_settings->salomePath = m_eSalomePath->text();
        bool isOk = false;
        int value = m_eSegmentsCount->text().toInt(&isOk);
        if (isOk && !(value <= 0 || value >= 100))
            m_settings->segments = m_eSegmentsCount->text().toInt();
        accept();
    });

    connect(m_cancel, &QPushButton::clicked, this, &QDialog::reject);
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

void SettingsDlg::showErrorMessage(const QString& msg)
{
    QMessageBox msgBox(this);
    msgBox.setWindowModality(Qt::WindowModal);
    msgBox.setIcon(QMessageBox::Warning);
    msgBox.setWindowTitle(tr("Error"));
    msgBox.setText(msg);
    msgBox.exec();
}

bool SettingsDlg::readParamsFromJSON()
{
    std::string setting_path = m_proj_dir + "/settings.json";
    QFile file(QString::fromStdString(setting_path));

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        qDebug() << "Failed to open settings.json for reading";
        return false;
    }

    QByteArray jsonData = file.readAll();
    file.close();

    QJsonParseError parseError;
    QJsonDocument jsonDoc = QJsonDocument::fromJson(jsonData, &parseError);

    if (parseError.error != QJsonParseError::NoError)
    {
        qDebug() << "Failed to parse JSON:" << parseError.errorString();
        qDebug() << "Error offset:" << parseError.offset;
        return false;
    }

        if (jsonDoc.isObject()) 
    {
        QJsonObject rootObj = jsonDoc.object();

        if (rootObj.contains("general") && rootObj["general"].isObject())
        {
            QJsonObject general = rootObj["general"].toObject();
            m_settings->salomePath = general["salome_path"].toString();
        }

        if (rootObj.contains("geom_params") && rootObj["geom_params"].isObject())
        {
            QJsonObject geom_params = rootObj["geom_params"].toObject();
            m_settings->segments = geom_params["segments"].toInt();
        }
    }
    else
    {
        return false;
    }

    return true;
}
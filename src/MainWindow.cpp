#include "MainWindow.h"

#include <QVBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QFormLayout>
#include <QValidator>
#include <QMessageBox>
#include <QRadioButton>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonValue>

#include <cstdlib>

MainWindow::MainWindow() : QWidget(), m_proj_dir(PROJECT_SOURCE_DIR)
{
    m_eBigDiametr = new MyLineEdit(QString::number(m_params.BigDiametr));
    m_eMidDiametr = new MyLineEdit(QString::number(m_params.MidDiametr));
    m_eLowDiametr = new MyLineEdit(QString::number(m_params.LowDiametr));
    m_eLength     = new MyLineEdit(QString::number(m_params.Length));
    m_ePreLength  = new MyLineEdit(QString::number(m_params.PreLength));
    m_eUpWidth    = new MyLineEdit(QString::number(m_params.UpWidth));
    m_eAngle      = new MyLineEdit(QString::number(m_params.Angle));
    m_eU          = new MyLineEdit(QString::number(m_params.U));
    m_eNu         = new MyLineEdit(QString::number(m_params.nu));

    QDoubleValidator* dv = new QDoubleValidator(0.1, 10000.0, 3);
    m_edits = {
        m_eBigDiametr, 
        m_eMidDiametr, 
        m_eLowDiametr,
        m_eLength,
        m_ePreLength,
        m_eUpWidth,
        m_eAngle,
        m_eU,
        m_eNu
    };
    for (QLineEdit* e : m_edits) 
    {
        //e->setFixedSize(width, height);
        e->setFixedWidth(g_button_width);
        e->setValidator(dv);
    }

    QRegularExpression rx("^[-+]?\\d*\\.?\\d+([eE][-+]?\\d+)?$");
    QRegularExpressionValidator *validator = new QRegularExpressionValidator(rx);
    m_eNu->setValidator(validator);
    m_eNu->setFixedWidth(g_button_width);

    QFormLayout* geomEdits = new QFormLayout();
    geomEdits->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
    geomEdits->setFormAlignment(Qt::AlignLeft | Qt::AlignTop);
    geomEdits->addRow("D:", m_eBigDiametr);
    geomEdits->addRow("M:", m_eMidDiametr);
    geomEdits->addRow("d:", m_eLowDiametr);
    geomEdits->addRow("L:", m_eLength);
    geomEdits->addRow("l:", m_ePreLength);
    geomEdits->addRow("W:", m_eUpWidth);
    geomEdits->addRow("A:", m_eAngle);

    m_bGeomParams = new QGroupBox(tr("Geom params [mm]"));
    m_bGeomParams->setLayout(geomEdits);
    m_bGeomParams->adjustSize();

    QFormLayout* physicsEdits = new QFormLayout();
    physicsEdits->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
    physicsEdits->setFormAlignment(Qt::AlignLeft | Qt::AlignTop);
    physicsEdits->addRow("U [m/s]:", m_eU);
    physicsEdits->addRow("nu [m^2/s]:", m_eNu);

    QVBoxLayout *RASModelRadioBtns = new QVBoxLayout();
    QRadioButton* kEpsilon = new QRadioButton("kEpsilon");
    kEpsilon->setChecked(true);
    RASModelRadioBtns->addWidget(kEpsilon);
    RASModelRadioBtns->addWidget(new QRadioButton("realizableKE"));
    RASModelRadioBtns->addWidget(new QRadioButton("kOmega"));
    RASModelRadioBtns->addWidget(new QRadioButton("kOmega2006"));
    RASModelRadioBtns->addWidget(new QRadioButton("kOmegaSST"));
    RASModelRadioBtns->addWidget(new QRadioButton("v2f"));
    RASModelRadioBtns->addWidget(new QRadioButton("ShihQuadraticKE"));
    RASModelRadioBtns->addWidget(new QRadioButton("LienCubicKE"));
    m_bRASModel = new QGroupBox(tr("RAS model"));
    m_bRASModel->setLayout(RASModelRadioBtns);

    QVBoxLayout* physicsLayout = new QVBoxLayout();
    physicsLayout->addLayout(physicsEdits);
    physicsLayout->addWidget(m_bRASModel);

    m_bPhysicsParams = new QGroupBox(tr("Physics params"));
    m_bPhysicsParams->setLayout(physicsLayout);
    m_bPhysicsParams->adjustSize();

    m_startBtn    = new QPushButton(tr("Solve"));
    m_settingsBtn = new QPushButton(tr("Settings"));
    m_startBtn->setFixedSize(g_button_width, g_button_height);
    m_settingsBtn->setFixedSize(g_button_width, g_button_height);
    m_settings = new Settings();

    QVBoxLayout* buttons = new QVBoxLayout();
    buttons->addWidget(m_bGeomParams);
    buttons->addWidget(m_bPhysicsParams);
    buttons->addStretch();
    buttons->addWidget(m_settingsBtn);
    buttons->addWidget(m_startBtn);

    QLabel *imageLabel = new QLabel();
    QPixmap img(":/scheme.png");
    imageLabel->setPixmap(img);

    QHBoxLayout* layout = new QHBoxLayout(this);
    layout->addLayout(buttons);
    layout->addWidget(imageLabel);

    m_statusDlg = new StatusDlg(this);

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
                showErrorMessage(tr("Input error"));
                e->setText(QString::number(e->old_value));
                return;
            }
            else if (value <= 0.0 || value > 10000.0)
            {
                showErrorMessage(tr("The value is outside the acceptable range"));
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
        dlg.setWindowTitle(tr("Settings"));
        dlg.exec();
    });

    connect(m_startBtn, &QPushButton::clicked, this, [this]()
    {
        writeParams();
        if (!isParamsValid())
        {
            return;
        }
        if (!writeParamsToJSON())
        {
            showErrorMessage("Failed write data to JSON");
            return;
        };
        if (!createMesh())
        {
            showErrorMessage("Failed to create mesh");
            return;
        }
        if (!solveOpenFOAM())
        {
            showErrorMessage("Failed to solve OpenFOAM");
            return;
        }
    });

    connect(m_statusDlg, &StatusDlg::openFoam, this, [=]()
    {
        std::string script = "cd " + m_proj_dir + "/openfoam; paraFoam";
        int result = system(script.c_str());
        if (result == 0)
        {
            qDebug() << "paraFoam good";
            return true;
        }
        else
        {
            qDebug() << "paraFoam bad! Code:" << result;
            return false;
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
    m_params.U          = m_eU         ->text().toDouble();
    m_params.nu         = m_eNu        ->text().toDouble();

    m_params.model      = getRASModelParam();
}

RASModel MainWindow::getRASModelParam()
{
    QList<QRadioButton*> buttons = m_bRASModel->findChildren<QRadioButton*>();
    QString btn_text("kEpsilon");
    for (QRadioButton* btn : buttons)
    {
        if (btn->isChecked())
        {
            btn_text = btn->text();
            break;
        }
    }

    return RASModelStringToEnum(btn_text);
}

RASModel MainWindow::RASModelStringToEnum(const QString& model)
{
    if (model == "kEpsilon")         return RASModel::kEpsilon;
    if (model == "realizableKE")     return RASModel::realizableKE;
    if (model == "kOmega")           return RASModel::kOmega;
    if (model == "kOmega2006")       return RASModel::kOmega2006;
    if (model == "kOmegaSST")        return RASModel::kOmegaSST;
    if (model == "v2f")              return RASModel::v2f;
    if (model == "ShihQuadraticKE")  return RASModel::ShihQuadraticKE;
    if (model == "LienCubicKE")      return RASModel::LienCubicKE;

    return RASModel::kEpsilon;
}

QString MainWindow::RASModelEnumToString(RASModel model)
{
    switch (model)
    {
    case RASModel::kEpsilon:            return "kEpsilon";
    case RASModel::realizableKE:        return "realizableKE";
    case RASModel::kOmega:              return "kOmega";
    case RASModel::kOmega2006:          return "kOmega2006";
    case RASModel::kOmegaSST:           return "kOmegaSST";
    case RASModel::v2f:                 return "v2f";
    case RASModel::ShihQuadraticKE:     return "ShihQuadraticKE";
    case RASModel::LienCubicKE:         return "LienCubicKE";
    default:                            return "kEpsilon";
    }
}

bool MainWindow::isParamsValid()
{
    // diametrs
    if (m_params.BigDiametr < m_params.MidDiametr ||
        m_params.BigDiametr < m_params.LowDiametr ||
        m_params.MidDiametr < m_params.LowDiametr)
    {
        showErrorMessage(tr("Incorrect diameter(s) value"));
        return false;
    }

    // angle
    if (m_params.Angle < 1.0 || m_params.Angle > 89.0)
    {
        showErrorMessage(tr("Incorrect A value"));
        return false;
    }

    // length
    if (m_params.Length < m_params.PreLength)
    {
        showErrorMessage(tr("Incorrect L value"));
        return false;
    }

    // U
    if (m_params.U <= 0.0 || m_params.U >= 10.0)
    {
        showErrorMessage(tr("Incorrect U value (must be from 0 to 10)"));
        return false;
    }

    return true;
}

bool MainWindow::writeParamsToJSON()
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

        if (rootObj.contains("geom_params") && rootObj["geom_params"].isObject())
        {
            QJsonObject geom_params = rootObj["geom_params"].toObject();
            geom_params["D"] = m_params.BigDiametr;
            geom_params["M"] = m_params.MidDiametr;
            geom_params["d"] = m_params.LowDiametr;
            geom_params["L"] = m_params.Length;
            geom_params["l"] = m_params.PreLength;
            geom_params["W"] = m_params.UpWidth;
            geom_params["A"] = m_params.Angle;
            geom_params["segments"] = m_settings->segments;
            rootObj["geom_params"] = geom_params;
        }

        if (rootObj.contains("fluid_params") && rootObj["fluid_params"].isObject())
        {
            QJsonObject fluid_params = rootObj["fluid_params"].toObject();
            fluid_params["U"] = m_params.U;
            fluid_params["nu"] = m_params.nu;
            fluid_params["RASModel"] = RASModelEnumToString(m_params.model);
            rootObj["fluid_params"] = fluid_params;
        }

        if (rootObj.contains("general") && rootObj["general"].isObject())
        {
            QJsonObject general = rootObj["general"].toObject();
            general["salome_path"] = m_settings->salomePath;
            rootObj["general"] = general;
        }

        jsonDoc.setObject(rootObj);
    }
    else
    {
        return false;
    }

    if (!file.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate))
    {
        qDebug() << "Failed open settings.json for writing";
        return false;
    }

    file.write(jsonDoc.toJson(QJsonDocument::Indented));
    file.close();

    return true;
}

void MainWindow::showErrorMessage(const QString& msg)
{
    QMessageBox msgBox(this);
    msgBox.setWindowModality(Qt::WindowModal);
    msgBox.setIcon(QMessageBox::Warning);
    msgBox.setWindowTitle(tr("Error"));
    msgBox.setText(msg);
    msgBox.exec();
}

bool MainWindow::createMesh()
{
    std::string script = "bash " + m_proj_dir + "/salome/run_script.sh";
    int result = system(script.c_str());
    if (result == 0)
    {
        qDebug() << "Mesh script successed!";
        return true;
    }
    else
    {
        qDebug() << "Mesh script failed! Code:" << result;
        return false;
    }
}

bool MainWindow::solveOpenFOAM()
{
    std::string path = m_proj_dir + "/openfoam";
    std::string setup_params = "python3 " + path + "/setup_params.py";
    std::string clean_script = path + "/clean.sh";
    std::string solve_script = path + "/solve.sh";

    int result = system(clean_script.c_str());
    if (result == 0)
    {
        qDebug() << "Clean up successed!";
    }
    else
    {
        qDebug() << "Clean up failed! Code:" << result;
        return false;
    }

    result = system(setup_params.c_str());
    if (result == 0)
    {
        qDebug() << "Params setup successed!";
    }
    else
    {
        qDebug() << "Params setup failed! Code:" << result;
        return false;
    }

    {
        m_statusDlg->setModal(true);
        m_statusDlg->run(QString(solve_script.c_str()));
        m_statusDlg->exec();
    }

    // result = system(solve_script.c_str());
    // if (result == 0)
    // {
    //     qDebug() << "Solving successed!";
    // }
    // else
    // {
    //     qDebug() << "Solving failed! Code:" << result;
    //     return false;
    // }

    return true;
}
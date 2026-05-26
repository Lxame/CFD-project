#pragma once

#include "Settings.h"
#include "StatusDlg.h"
#include "utils.h"

#include <QPushButton>
#include <QGroupBox>

enum RASModel
{
    kEpsilon,
    realizableKE,
    kOmega,
    kOmega2006,
    kOmegaSST,
    v2f,
    ShihQuadraticKE,
    LienCubicKE
};

struct Params 
{
    // geom
    double BigDiametr    { 300.0 };
    double MidDiametr    { 150.0 };
    double LowDiametr    { 100.0 };
    double Length        { 350.0 };
    double PreLength     { 100.0 };
    double UpWidth       { 20.0  };
    double Angle         { 30.0  };

    // physics
    double U             { 0.1   };
    double nu            { 1.006e-06 };
    RASModel model       { RASModel::kEpsilon };
};

class MainWindow : public QWidget
{
    Q_OBJECT
public:
    MainWindow();
    ~MainWindow();

    MainWindow(const MainWindow&) = delete;
    MainWindow(MainWindow&&) = delete;
    MainWindow& operator=(const MainWindow&) = delete;
    MainWindow& operator=(MainWindow&&) = delete;

private:
    QGroupBox*  m_bGeomParams;
    QGroupBox*  m_bPhysicsParams;
    QGroupBox*  m_bRASModel;

    MyLineEdit* m_eBigDiametr;
    MyLineEdit* m_eMidDiametr;
    MyLineEdit* m_eLowDiametr;
    MyLineEdit* m_eLength;
    MyLineEdit* m_ePreLength;
    MyLineEdit* m_eUpWidth;
    MyLineEdit* m_eAngle;
    MyLineEdit* m_eU;
    MyLineEdit* m_eNu;
    QList<MyLineEdit*> m_edits;

    QPushButton* m_startBtn;
    QPushButton* m_settingsBtn;

    StatusDlg* m_statusDlg;

    Params m_params;
    Settings* m_settings;
    std::string m_proj_dir;

    void setupConnects();
    void writeParams();
    bool writeParamsToJSON();
    bool isParamsValid();
    void showErrorMessage(const QString& msg);

    bool createMesh();
    bool solveOpenFOAM();

    RASModel getRASModelParam();
    RASModel RASModelStringToEnum(const QString& model);
    QString  RASModelEnumToString(RASModel model);
};
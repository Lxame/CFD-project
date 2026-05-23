#pragma once

#include "Settings.h"

#include <QLineEdit>
#include <QPushButton>
#include <QKeyEvent>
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

class MyLineEdit : public QLineEdit
{
public:
    MyLineEdit(QString value, QWidget* parent = nullptr) : QLineEdit(value, parent) 
    {
        bool isOk = false;
        old_value = value.toDouble(&isOk);
        if (!isOk) old_value = 0.0;
    }

    bool isCallOk = false;
    bool isPressEsc = false;
    double old_value = 0.0;

    void keyPressEvent(QKeyEvent* event) override
    {
        if (event->key() == Qt::Key_Plus ||
            event->key() == Qt::Key_plusminus ||
            event->key() == Qt::Key_Minus ||
            event->key() == Qt::Key_Comma)
        {
            return;
        }
        else if (event->key() == Qt::Key_Enter || event->key() == Qt::Key_Return)
        {
            isCallOk = true;
            editingFinished();
            if (isCallOk == true)
            {
                QLineEdit::keyPressEvent(event);
                isCallOk = false;
            }
        }
        else if (event->key() == Qt::Key_Escape)
        {
            isPressEsc = true;
            QLineEdit::keyPressEvent(event);
        }
        else
        {
            QLineEdit::keyPressEvent(event);
        }
    }

    void mouseDoubleClickEvent(QMouseEvent* e) override
    {
        selectAll();
    }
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

    Params m_params;
    Settings* m_settings;
    std::string m_proj_dir;

    void setupConnects();
    void writeParams();
    bool writeParamsToJSON();
    bool isParamsValid();
    void showErrorMessage(QString msg);

    bool createMesh();
    bool solveOpenFOAM();

    RASModel getRASModelParam();
    RASModel RASModelStringToEnum(const QString& model);
    QString  RASModelEnumToString(RASModel model);
};
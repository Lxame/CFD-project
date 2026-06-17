#pragma once

#include "utils.h"

#include <QDialog>
#include <QPushButton>

struct Settings
{
    QString salomePath { "/home/matvey/SALOME" };
    int     segments   { 30 };
};

class SettingsDlg : public QDialog
{
    Q_OBJECT
public:
    SettingsDlg(Settings* settings, QWidget* parent = nullptr);
    ~SettingsDlg();

    SettingsDlg(const SettingsDlg&) = delete;
    SettingsDlg(SettingsDlg&&) = delete;
    SettingsDlg& operator=(const SettingsDlg&) = delete;
    SettingsDlg& operator=(SettingsDlg&) = delete;

private:
    MyLineEdit*  m_eSalomePath;
    MyLineEdit*  m_eSegmentsCount;
    QPushButton* m_ok;
    QPushButton* m_cancel;

    Settings* m_settings;
    std::string m_proj_dir;

    void setupConnects();
    void showErrorMessage(const QString& msg);
    bool readParamsFromJSON();

public slots:
    void openSalomePathDlg();
};
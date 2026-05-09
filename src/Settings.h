#pragma once

#include <QDialog>
#include <QLineEdit>
#include <QPushButton>

struct Settings
{
    QString salomePath { "/home/matvey/SALOME/salome" };
};

class SettingsDlg : public QDialog
{
public:
    SettingsDlg(Settings* settings, QWidget* parent = nullptr);
    ~SettingsDlg();

    SettingsDlg(const SettingsDlg&) = delete;
    SettingsDlg(SettingsDlg&&) = delete;
    SettingsDlg& operator=(const SettingsDlg&) = delete;
    SettingsDlg& operator=(SettingsDlg&) = delete;

private:
    QLineEdit* m_eSalomePath;
    QPushButton* m_ok;
    QPushButton* m_cancel;

    Settings* m_settings;
};
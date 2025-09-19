#ifndef SIDESELECTIONDIALOG_H
#define SIDESELECTIONDIALOG_H

#include <QDialog>

namespace Ui {
class SideSelectionDialog;
}

class SideSelectionDialog : public QDialog
{
    Q_OBJECT

public:
    explicit SideSelectionDialog(QWidget *parent = nullptr);
    ~SideSelectionDialog();

    bool isWhite() const;

private slots:
    void on_whiteButton_clicked();
    void on_blackButton_clicked();

private:
    Ui::SideSelectionDialog *ui;
    bool whiteSelected;
};

#endif // SIDESELECTIONDIALOG_H

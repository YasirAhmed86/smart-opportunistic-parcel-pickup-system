#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLineEdit>
#include <QComboBox>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QPushButton>
#include <QTextEdit>
#include <QLabel>
#include <QCheckBox>

#include "models.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void submitCustomerRequest();
    void acceptDriverRequest();
    void rejectDriverRequest();

private:
    QLineEdit *customerNameInput;
    QLineEdit *phoneNumberInput;
    QLineEdit *emailInput;
    QLineEdit *customerAddressInput;

    QComboBox *deliveryTypeComboBox;
    QComboBox *pickupComboBox;
    QComboBox *dropoffComboBox;

    QSpinBox *packageSizeSpinBox;
    QLineEdit *requestTimeInput;

    QDoubleSpinBox *maxDropoffDistanceInput;
    QDoubleSpinBox *maxPickupDistanceInput;

    QCheckBox *fragileCheckBox;
    QCheckBox *inspectionConsentCheckBox;
    QCheckBox *prohibitedItemsCheckBox;

    QPushButton *submitButton;
    QPushButton *acceptButton;
    QPushButton *rejectButton;

    QTextEdit *driverRequestDisplay;
    QTextEdit *customerNotificationDisplay;
    QLabel *statusLabel;

    std::vector<Van> vans;
    PickupRequest currentRequest;
    std::vector<MatchResult> candidates;
    int currentCandidateIndex;

    void setupCustomerGui();
    void showDriverRequest();
    void showCustomerNotification(const Van& van, const MatchResult& result);
    Coordinate getCoordinateFromArea(const QString& areaName);
};

#endif
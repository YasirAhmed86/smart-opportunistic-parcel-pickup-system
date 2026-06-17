#ifndef CUSTOMERWINDOW_H
#define CUSTOMERWINDOW_H

#include <QWidget>
#include <QLineEdit>
#include <QComboBox>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QCheckBox>
#include <QPushButton>

#include "models.h"

class CustomerWindow : public QWidget
{
    Q_OBJECT

public:
    explicit CustomerWindow(QWidget *parent = nullptr);

signals:
    void customerRequestSubmitted(const PickupRequest& request);

private slots:
    void submitRequest();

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

    void setupUi();
    Coordinate getCoordinateFromArea(const QString& areaName);
};

#endif
#include "customerwindow.h"

#include <QVBoxLayout>
#include <QFormLayout>
#include <QMessageBox>
#include <QStringList>

CustomerWindow::CustomerWindow(QWidget *parent)
    : QWidget(parent)
{
    setupUi();
}

void CustomerWindow::setupUi()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    QFormLayout *formLayout = new QFormLayout();

    customerNameInput = new QLineEdit();
    phoneNumberInput = new QLineEdit();
    emailInput = new QLineEdit();
    customerAddressInput = new QLineEdit();

    deliveryTypeComboBox = new QComboBox();
    deliveryTypeComboBox->addItems({
        "Shop/Brand to Customer",
        "Customer Return to Shop",
        "Customer to Customer"
    });

    pickupComboBox = new QComboBox();
    dropoffComboBox = new QComboBox();

    QStringList areas = {
        "Piazza del Campo",
        "Siena Train Station",
        "Duomo di Siena",
        "Antiporto",
        "Acquacalda",
        "Porta Romana",
        "University of Siena",
        "San Miniato",
        "Fortezza Medicea",
        "Due Ponti"
    };

    pickupComboBox->addItems(areas);
    dropoffComboBox->addItems(areas);

    packageSizeSpinBox = new QSpinBox();
    packageSizeSpinBox->setMinimum(1);
    packageSizeSpinBox->setMaximum(10);

    requestTimeInput = new QLineEdit();
    requestTimeInput->setText("11:15");

    maxDropoffDistanceInput = new QDoubleSpinBox();
    maxDropoffDistanceInput->setMinimum(0.5);
    maxDropoffDistanceInput->setMaximum(20.0);
    maxDropoffDistanceInput->setValue(2.0);

    maxPickupDistanceInput = new QDoubleSpinBox();
    maxPickupDistanceInput->setMinimum(0.5);
    maxPickupDistanceInput->setMaximum(20.0);
    maxPickupDistanceInput->setValue(2.0);

    fragileCheckBox = new QCheckBox("Parcel contains fragile items");

    inspectionConsentCheckBox =
        new QCheckBox("Driver may inspect/open parcel in emergency or safety situations");

    prohibitedItemsCheckBox =
        new QCheckBox("I confirm the parcel does NOT contain food, weapons, illegal substances, hazardous materials, or prohibited items");

    submitButton = new QPushButton("Generate Pickup Request");

    formLayout->addRow("Customer Name:", customerNameInput);
    formLayout->addRow("Phone Number:", phoneNumberInput);
    formLayout->addRow("Email Address:", emailInput);
    formLayout->addRow("Customer Address:", customerAddressInput);
    formLayout->addRow("Delivery Type:", deliveryTypeComboBox);
    formLayout->addRow("Pickup Area:", pickupComboBox);
    formLayout->addRow("Drop-off Area:", dropoffComboBox);
    formLayout->addRow("Package Size:", packageSizeSpinBox);
    formLayout->addRow("Request Time:", requestTimeInput);
    formLayout->addRow("Maximum Customer Drop-off Distance (km):", maxDropoffDistanceInput);
    formLayout->addRow("Maximum Receiver Pickup Distance (km):", maxPickupDistanceInput);
    formLayout->addRow("", fragileCheckBox);
    formLayout->addRow("", inspectionConsentCheckBox);
    formLayout->addRow("", prohibitedItemsCheckBox);

    mainLayout->addLayout(formLayout);
    mainLayout->addWidget(submitButton);

    setWindowTitle("Customer Pickup Request");
    resize(900, 550);

    connect(submitButton, &QPushButton::clicked,
            this, &CustomerWindow::submitRequest);
}

Coordinate CustomerWindow::getCoordinateFromArea(const QString& areaName)
{
    if (areaName == "Piazza del Campo")
        return {"Piazza del Campo", 43.3188, 11.3308};

    if (areaName == "Siena Train Station")
        return {"Siena Train Station", 43.3315, 11.3221};

    if (areaName == "Duomo di Siena")
        return {"Duomo di Siena", 43.3177, 11.3286};

    if (areaName == "Antiporto")
        return {"Antiporto", 43.3288, 11.3199};

    if (areaName == "Acquacalda")
        return {"Acquacalda", 43.3382, 11.3045};

    if (areaName == "Porta Romana")
        return {"Porta Romana", 43.3121, 11.3392};

    if (areaName == "University of Siena")
        return {"University of Siena", 43.3179, 11.3326};

    if (areaName == "San Miniato")
        return {"San Miniato", 43.3452, 11.3261};

    if (areaName == "Fortezza Medicea")
        return {"Fortezza Medicea", 43.3235, 11.3236};

    if (areaName == "Due Ponti")
        return {"Due Ponti", 43.3095, 11.3510};

    return {"Piazza del Campo", 43.3188, 11.3308};
}

void CustomerWindow::submitRequest()
{
    if (!prohibitedItemsCheckBox->isChecked()) {
        QMessageBox::warning(
            this,
            "Request Rejected",
            "Pickup request cannot be generated because parcel policy confirmation was not accepted.\n\n"
            "Company policy prohibits transportation of food, weapons, illegal substances, hazardous materials, or restricted items."
        );
        return;
    }

    PickupRequest request = {
        101,
        customerNameInput->text().toStdString(),
        phoneNumberInput->text().toStdString(),
        emailInput->text().toStdString(),
        customerAddressInput->text().toStdString(),
        deliveryTypeComboBox->currentText().toStdString(),
        getCoordinateFromArea(pickupComboBox->currentText()),
        getCoordinateFromArea(dropoffComboBox->currentText()),
        packageSizeSpinBox->value(),
        requestTimeInput->text().toStdString(),
        maxDropoffDistanceInput->value(),
        maxPickupDistanceInput->value(),
        fragileCheckBox->isChecked(),
        inspectionConsentCheckBox->isChecked(),
        prohibitedItemsCheckBox->isChecked()
    };

    emit customerRequestSubmitted(request);
}
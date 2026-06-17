#include "mainwindow.h"

#include "sample.h"
#include "matching_engine.h"

#include <QWidget>
#include <QVBoxLayout>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QStringList>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      currentCandidateIndex(0)
{
    vans = createSampleVans();
    setupCustomerGui();
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupCustomerGui()
{
    QWidget *centralWidget = new QWidget(this);

    QVBoxLayout *mainLayout = new QVBoxLayout();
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
        new QCheckBox(
            "Driver may inspect/open parcel in emergency or safety situations"
        );

    prohibitedItemsCheckBox =
        new QCheckBox(
            "I confirm the parcel does NOT contain food, weapons, illegal substances, hazardous materials, or prohibited items"
        );

    formLayout->addRow("Customer Name:", customerNameInput);
    formLayout->addRow("Phone Number:", phoneNumberInput);
    formLayout->addRow("Email Address:", emailInput);
    formLayout->addRow("Customer Address:", customerAddressInput);

    formLayout->addRow("Delivery Type:", deliveryTypeComboBox);

    formLayout->addRow("Pickup Area:", pickupComboBox);
    formLayout->addRow("Drop-off Area:", dropoffComboBox);

    formLayout->addRow("Package Size:", packageSizeSpinBox);
    formLayout->addRow("Request Time:", requestTimeInput);

    formLayout->addRow(
        "Maximum Customer Drop-off Distance (km):",
        maxDropoffDistanceInput
    );

    formLayout->addRow(
        "Maximum Receiver Pickup Distance (km):",
        maxPickupDistanceInput
    );

    formLayout->addRow("", fragileCheckBox);
    formLayout->addRow("", inspectionConsentCheckBox);
    formLayout->addRow("", prohibitedItemsCheckBox);

    submitButton = new QPushButton("Generate Pickup Request");

    driverRequestDisplay = new QTextEdit();
    driverRequestDisplay->setReadOnly(true);

    customerNotificationDisplay = new QTextEdit();
    customerNotificationDisplay->setReadOnly(true);

    acceptButton = new QPushButton("Accept");
    rejectButton = new QPushButton("Reject");

    acceptButton->setEnabled(false);
    rejectButton->setEnabled(false);

    statusLabel = new QLabel("Waiting for customer request...");

    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(acceptButton);
    buttonLayout->addWidget(rejectButton);

    mainLayout->addLayout(formLayout);
    mainLayout->addWidget(submitButton);

    mainLayout->addWidget(new QLabel("Driver Window"));
    mainLayout->addWidget(driverRequestDisplay);

    mainLayout->addLayout(buttonLayout);

    mainLayout->addWidget(new QLabel("Customer Notification Window"));
    mainLayout->addWidget(customerNotificationDisplay);

    mainLayout->addWidget(statusLabel);

    centralWidget->setLayout(mainLayout);
    setCentralWidget(centralWidget);

    setWindowTitle("Opportunistic Pickup Matching System");
    resize(1000, 850);

    connect(submitButton, &QPushButton::clicked,
            this, &MainWindow::submitCustomerRequest);

    connect(acceptButton, &QPushButton::clicked,
            this, &MainWindow::acceptDriverRequest);

    connect(rejectButton, &QPushButton::clicked,
            this, &MainWindow::rejectDriverRequest);
}

Coordinate MainWindow::getCoordinateFromArea(const QString& areaName)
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

void MainWindow::submitCustomerRequest()
{
    if (!prohibitedItemsCheckBox->isChecked()) {

        QMessageBox::warning(
            this,
            "Request Rejected",
            "Pickup request cannot be generated because parcel policy confirmation was not accepted.\n\n"
            "Company policy prohibits transportation of illegal or restricted items."
        );

        return;
    }

    currentCandidateIndex = 0;

    currentRequest = {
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

    candidates = findCandidateVans(
        vans,
        currentRequest,
        3.0
    );

    showDriverRequest();
}

void MainWindow::showDriverRequest()
{
    if (candidates.empty()) {

        driverRequestDisplay->setText(
            "No suitable drivers found for this request."
        );

        return;
    }

    if (currentCandidateIndex >= static_cast<int>(candidates.size())) {

        driverRequestDisplay->setText(
            "All candidate drivers rejected this request."
        );

        return;
    }

    MatchResult result = candidates[currentCandidateIndex];
    Van van = vans[result.vanIndex];

    int rating = 1;

    if (result.distanceKm <= 0.5)
        rating = 5;
    else if (result.distanceKm <= 1.0)
        rating = 4;
    else if (result.distanceKm <= 1.5)
        rating = 3;
    else if (result.distanceKm <= 2.0)
        rating = 2;
    else
        rating = 1;

    QString stars;

    for (int i = 0; i < rating; i++)
        stars += "★";

    for (int i = rating; i < 5; i++)
        stars += "☆";

    QString message;

    message += "Driver Request Notification\n";
    message += "-----------------------------\n\n";

    message += "Company: " + QString::fromStdString(van.companyName) + "\n";
    message += "Driver: " + QString::fromStdString(van.driverName) + "\n";
    message += "Driver Phone: " + QString::fromStdString(van.driverPhone) + "\n";
    message += "Van ID: " + QString::number(van.vanId) + "\n\n";

    message += "Customer Name: "
            + QString::fromStdString(currentRequest.customerName) + "\n";

    message += "Delivery Type: "
            + QString::fromStdString(currentRequest.deliveryType) + "\n";

    message += "Pickup Area: "
            + QString::fromStdString(currentRequest.pickupLocation.name) + "\n";

    message += "Drop-off Area: "
            + QString::fromStdString(currentRequest.dropoffLocation.name) + "\n";

    message += "Fragile Parcel: ";
    message += currentRequest.isFragile ? "YES\n" : "NO\n";

    message += "Inspection Consent: ";
    message += currentRequest.inspectionConsent ? "YES\n" : "NO\n";

    message += "\nNearest Route Point: "
            + QString::fromStdString(result.nearestRoutePoint.name) + "\n";

    message += "Distance From Route: "
            + QString::number(result.distanceKm, 'f', 2) + " km\n";

    message += "Pickup/Drop-off Rating: "
            + stars + " (" + QString::number(rating) + "/5)\n";

    driverRequestDisplay->setText(message);

    acceptButton->setEnabled(true);
    rejectButton->setEnabled(true);

    statusLabel->setText("Waiting for driver decision...");
}

void MainWindow::showCustomerNotification(
    const Van& van,
    const MatchResult& result
)
{
    QString message;

    message += "Pickup Request Assigned Successfully\n";
    message += "--------------------------------------\n\n";

    message += "Company: "
            + QString::fromStdString(van.companyName) + "\n";

    message += "Driver Name: "
            + QString::fromStdString(van.driverName) + "\n";

    message += "Driver Phone: "
            + QString::fromStdString(van.driverPhone) + "\n";

    message += "Van ID: "
            + QString::number(van.vanId) + "\n";

    message += "Pickup Meeting Point: "
            + QString::fromStdString(result.nearestRoutePoint.name) + "\n";

    message += "Distance From Driver Route: "
            + QString::number(result.distanceKm, 'f', 2) + " km\n";

    customerNotificationDisplay->setText(message);
}

void MainWindow::acceptDriverRequest()
{
    MatchResult result = candidates[currentCandidateIndex];

    Van& van = vans[result.vanIndex];

    van.capacityUsed += currentRequest.packageSize;

    showCustomerNotification(van, result);

    statusLabel->setText(
        "Pickup request accepted successfully."
    );

    acceptButton->setEnabled(false);
    rejectButton->setEnabled(false);
}

void MainWindow::rejectDriverRequest()
{
    currentCandidateIndex++;
    showDriverRequest();
}
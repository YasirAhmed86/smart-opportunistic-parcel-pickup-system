#include "driverwindow.h"

#include "matching_engine.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>

DriverWindow::DriverWindow(
    const PickupRequest& request,
    const std::vector<Van>& vansList,
    QWidget *parent
    )
    : QWidget(parent),
    currentRequest(request),
    vans(vansList),
    currentCandidateIndex(0)
{
    candidates = findCandidateVans(
        vans,
        currentRequest,
        3.0
        );

    setupUi();
    showCurrentDriverRequest();
}

void DriverWindow::setupUi()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    QLabel *titleLabel = new QLabel("Driver Decision Window");

    driverRequestDisplay = new QTextEdit();
    driverRequestDisplay->setReadOnly(true);

    acceptButton = new QPushButton("Accept Request");
    rejectButton = new QPushButton("Reject Request");

    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(acceptButton);
    buttonLayout->addWidget(rejectButton);

    mainLayout->addWidget(titleLabel);
    mainLayout->addWidget(driverRequestDisplay);
    mainLayout->addLayout(buttonLayout);

    setWindowTitle("Driver Request Decision");
    resize(850, 600);

    connect(acceptButton, &QPushButton::clicked,
            this, &DriverWindow::acceptRequest);

    connect(rejectButton, &QPushButton::clicked,
            this, &DriverWindow::rejectRequest);
}

QString DriverWindow::createRatingText(double distanceKm)
{
    int rating = 1;

    if (distanceKm <= 0.5)
        rating = 5;
    else if (distanceKm <= 1.0)
        rating = 4;
    else if (distanceKm <= 1.5)
        rating = 3;
    else if (distanceKm <= 2.0)
        rating = 2;
    else
        rating = 1;

    QString stars;

    for (int i = 0; i < rating; i++)
        stars += "★";

    for (int i = rating; i < 5; i++)
        stars += "☆";

    return stars + " (" + QString::number(rating) + "/5)";
}

void DriverWindow::showCurrentDriverRequest()
{
    if (candidates.empty()) {
        driverRequestDisplay->setText(
            "No suitable drivers found for this pickup request.\n\n"
            "Possible reasons:\n"
            "- No active van at the selected time\n"
            "- No van close enough to the pickup area\n"
            "- No van with enough available capacity"
            );

        acceptButton->setEnabled(false);
        rejectButton->setEnabled(false);

        emit allDriversRejected();
        return;
    }

    if (currentCandidateIndex >= static_cast<int>(candidates.size())) {
        driverRequestDisplay->setText(
            "All candidate drivers rejected this pickup request."
            );

        acceptButton->setEnabled(false);
        rejectButton->setEnabled(false);

        emit allDriversRejected();
        return;
    }

    MatchResult result = candidates[currentCandidateIndex];
    Van van = vans[result.vanIndex];

    QString message;

    message += "Driver Request Notification\n";
    message += "-----------------------------\n";

    message += "Company: "
               + QString::fromStdString(van.companyName) + "\n";

    message += "Driver: "
               + QString::fromStdString(van.driverName) + "\n";

    message += "Driver Phone: "
               + QString::fromStdString(van.driverPhone) + "\n";

    message += "Van ID: "
               + QString::number(van.vanId) + "\n";

    message += "Active Time: "
               + QString::fromStdString(van.startTime)
               + " - "
               + QString::fromStdString(van.endTime) + "\n";

    message += "Available Capacity: "
               + QString::number(van.availableCapacity()) + "\n\n";

    message += "Customer Information\n";
    message += "--------------------\n";

    message += "Customer Name: "
               + QString::fromStdString(currentRequest.customerName) + "\n";

    message += "Customer Phone: "
               + QString::fromStdString(currentRequest.phoneNumber) + "\n";

    message += "Customer Email: "
               + QString::fromStdString(currentRequest.emailAddress) + "\n";

    message += "Return Address: "
               + QString::fromStdString(currentRequest.customerAddress) + "\n";

    message += "Delivery Type: "
               + QString::fromStdString(currentRequest.deliveryType) + "\n";

    message += "Pickup Area: "
               + QString::fromStdString(currentRequest.pickupLocation.name) + "\n";

    message += "Drop-off Area: "
               + QString::fromStdString(currentRequest.dropoffLocation.name) + "\n";

    message += "Package Size: "
               + QString::number(currentRequest.packageSize) + "\n";

    message += "Request Time: "
               + QString::fromStdString(currentRequest.requestTime) + "\n";

    message += "Fragile Parcel: ";
    message += currentRequest.isFragile ? "YES\n" : "NO\n";

    message += "Inspection Consent: ";
    message += currentRequest.inspectionConsent ? "YES\n\n" : "NO\n\n";

    message += "Matching Information\n";
    message += "--------------------\n";

    message += "Nearest Route Point: "
               + QString::fromStdString(result.nearestRoutePoint.name) + "\n";

    message += "Distance From Route: "
               + QString::number(result.distanceKm, 'f', 2) + " km\n";

    message += "Pickup/Drop-off Rating: "
               + createRatingText(result.distanceKm) + "\n\n";

    message += "Driver can now accept or reject this pickup request.";

    driverRequestDisplay->setText(message);
}

void DriverWindow::acceptRequest()
{
    if (currentCandidateIndex >= static_cast<int>(candidates.size())) {
        return;
    }

    MatchResult result = candidates[currentCandidateIndex];
    Van van = vans[result.vanIndex];

    emit driverAccepted(van, result);

    acceptButton->setEnabled(false);
    rejectButton->setEnabled(false);

    close();
}

void DriverWindow::rejectRequest()
{
    currentCandidateIndex++;
    showCurrentDriverRequest();
}
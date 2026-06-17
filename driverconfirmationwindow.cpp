#include "driverconfirmationwindow.h"

#include <QVBoxLayout>
#include <QLabel>

DriverConfirmationWindow::DriverConfirmationWindow(
    const Van& van,
    const MatchResult& result,
    QWidget *parent
    )
    : QWidget(parent)
{
    setupUi(van, result);
}

void DriverConfirmationWindow::setupUi(
    const Van& van,
    const MatchResult& result
    )
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    QLabel *titleLabel = new QLabel("Customer Confirmation Window");

    confirmationDisplay = new QTextEdit();
    confirmationDisplay->setReadOnly(true);

    QString message;

    message += "Pickup Request Assigned Successfully\n";
    message += "--------------------------------------\n\n";

    message += "Assigned Company: "
               + QString::fromStdString(van.companyName) + "\n";

    message += "Driver Name: "
               + QString::fromStdString(van.driverName) + "\n";

    message += "Driver Phone: "
               + QString::fromStdString(van.driverPhone) + "\n";

    message += "Van ID: "
               + QString::number(van.vanId) + "\n\n";

    message += "Pickup Meeting Point: "
               + QString::fromStdString(result.nearestRoutePoint.name) + "\n";

    message += "Distance From Driver Route: "
               + QString::number(result.distanceKm, 'f', 2) + " km\n";

    message += "Pickup/Drop-off Rating: "
               + createRatingText(result.distanceKm) + "\n";

    confirmationDisplay->setText(message);

    mainLayout->addWidget(titleLabel);
    mainLayout->addWidget(confirmationDisplay);

    setWindowTitle("Customer Pickup Confirmation");
    resize(750, 400);
}

QString DriverConfirmationWindow::createRatingText(double distanceKm)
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
#include <QApplication>

#include "customerwindow.h"
#include "driverwindow.h"
#include "driverconfirmationwindow.h"
#include "sample.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    std::vector<Van> vans = createSampleVans();

    CustomerWindow customerWindow;
    customerWindow.show();

    QObject::connect(
        &customerWindow,
        &CustomerWindow::customerRequestSubmitted,
        [&vans](const PickupRequest& request) {

            DriverWindow *driverWindow =
                new DriverWindow(request, vans);

            QObject::connect(
                driverWindow,
                &DriverWindow::driverAccepted,
                [](const Van& van, const MatchResult& result) {

                    DriverConfirmationWindow *confirmationWindow =
                        new DriverConfirmationWindow(van, result);

                    confirmationWindow->show();
                }
                );

            driverWindow->show();
        }
        );

    return app.exec();
}
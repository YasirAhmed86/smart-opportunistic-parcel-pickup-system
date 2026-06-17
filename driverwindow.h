#ifndef DRIVERWINDOW_H
#define DRIVERWINDOW_H

#include <QWidget>
#include <QTextEdit>
#include <QPushButton>

#include "models.h"

class DriverWindow : public QWidget
{
    Q_OBJECT

public:
    explicit DriverWindow(
        const PickupRequest& request,
        const std::vector<Van>& vans,
        QWidget *parent = nullptr
        );

signals:
    void driverAccepted(const Van& van, const MatchResult& result);
    void allDriversRejected();

private slots:
    void acceptRequest();
    void rejectRequest();

private:
    PickupRequest currentRequest;
    std::vector<Van> vans;
    std::vector<MatchResult> candidates;
    int currentCandidateIndex;

    QTextEdit *driverRequestDisplay;
    QPushButton *acceptButton;
    QPushButton *rejectButton;

    void setupUi();
    void showCurrentDriverRequest();
    QString createRatingText(double distanceKm);
};

#endif
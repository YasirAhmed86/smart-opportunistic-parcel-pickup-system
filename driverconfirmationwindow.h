#ifndef DRIVERCONFIRMATIONWINDOW_H
#define DRIVERCONFIRMATIONWINDOW_H

#include <QWidget>
#include <QTextEdit>

#include "models.h"

class DriverConfirmationWindow : public QWidget
{
    Q_OBJECT

public:
    explicit DriverConfirmationWindow(
        const Van& van,
        const MatchResult& result,
        QWidget *parent = nullptr
        );

private:
    QTextEdit *confirmationDisplay;

    void setupUi(
        const Van& van,
        const MatchResult& result
        );

    QString createRatingText(double distanceKm);
};

#endif
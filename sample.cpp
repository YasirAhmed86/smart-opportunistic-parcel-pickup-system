#include "sample.h"

std::vector<Van> createSampleVans() {
    std::vector<Van> vans;

    // DHL - 4 vans
    vans.push_back({
        1, "DHL", "Marco Rossi", "+39 320 100 0001", "08:00", "10:00",
        {
            {"Siena Train Station", 43.3315, 11.3221},
            {"Antiporto", 43.3288, 11.3199},
            {"Piazza del Campo", 43.3188, 11.3308}
        },
        10, 3
    });

    vans.push_back({
        2, "DHL", "Luca Bianchi", "+39 320 100 0002", "10:00", "12:00",
        {
            {"Acquacalda", 43.3382, 11.3045},
            {"Fortezza Medicea", 43.3235, 11.3236},
            {"Duomo di Siena", 43.3177, 11.3286}
        },
        12, 4
    });

    vans.push_back({
        3, "DHL", "Giulia Conti", "+39 320 100 0003", "12:00", "14:00",
        {
            {"San Miniato", 43.3452, 11.3261},
            {"Scacciapensieri", 43.3390, 11.3320},
            {"University of Siena", 43.3179, 11.3326}
        },
        9, 2
    });

    vans.push_back({
        4, "DHL", "Andrea Moretti", "+39 320 100 0004", "14:00", "16:00",
        {
            {"Porta Romana", 43.3121, 11.3392},
            {"Due Ponti", 43.3095, 11.3510},
            {"Viale Toselli", 43.3160, 11.3580}
        },
        11, 6
    });

    // Poste Italiane - 4 vans
    vans.push_back({
        5, "Poste Italiane", "Francesca Neri", "+39 320 100 0005", "08:30", "10:30",
        {
            {"Costalpino", 43.3000, 11.2900},
            {"Porta San Marco", 43.3137, 11.3233},
            {"Piazza del Campo", 43.3188, 11.3308}
        },
        8, 3
    });

    vans.push_back({
        6, "Poste Italiane", "Matteo Ricci", "+39 320 100 0006", "10:30", "12:30",
        {
            {"Taverne d'Arbia", 43.2826, 11.3891},
            {"Isola d'Arbia", 43.2792, 11.3706},
            {"Porta Romana", 43.3121, 11.3392}
        },
        10, 5
    });

    vans.push_back({
        7, "Poste Italiane", "Elena Galli", "+39 320 100 0007", "12:30", "14:30",
        {
            {"Ravacciano", 43.3228, 11.3387},
            {"Siena Train Station", 43.3315, 11.3221},
            {"Acquacalda", 43.3382, 11.3045}
        },
        9, 1
    });

    vans.push_back({
        8, "Poste Italiane", "Davide Romano", "+39 320 100 0008", "14:30", "16:30",
        {
            {"University of Siena", 43.3179, 11.3326},
            {"San Prospero", 43.3222, 11.3265},
            {"Fortezza Medicea", 43.3235, 11.3236}
        },
        7, 2
    });

    // FedEx - 4 vans
    vans.push_back({
        9, "FedEx", "Sara Mancini", "+39 320 100 0009", "09:00", "11:00",
        {
            {"Viale Toselli", 43.3160, 11.3580},
            {"Due Ponti", 43.3095, 11.3510},
            {"Porta Romana", 43.3121, 11.3392}
        },
        13, 7
    });

    vans.push_back({
        10, "FedEx", "Alessandro Ferri", "+39 320 100 0010", "11:00", "13:00",
        {
            {"Siena Train Station", 43.3315, 11.3221},
            {"Scacciapensieri", 43.3390, 11.3320},
            {"San Miniato", 43.3452, 11.3261}
        },
        12, 6
    });

    vans.push_back({
        11, "FedEx", "Chiara Lombardi", "+39 320 100 0011", "13:00", "15:00",
        {
            {"Duomo di Siena", 43.3177, 11.3286},
            {"Piazza del Campo", 43.3188, 11.3308},
            {"Ravacciano", 43.3228, 11.3387}
        },
        10, 4
    });

    vans.push_back({
        12, "FedEx", "Roberto Greco", "+39 320 100 0012", "15:00", "17:00",
        {
            {"Costalpino", 43.3000, 11.2900},
            {"Antiporto", 43.3288, 11.3199},
            {"Siena Train Station", 43.3315, 11.3221}
        },
        11, 5
    });

    // GLS - 4 vans
    vans.push_back({
        13, "GLS", "Paolo Esposito", "+39 320 100 0013", "08:00", "10:00",
        {
            {"Acquacalda", 43.3382, 11.3045},
            {"San Prospero", 43.3222, 11.3265},
            {"Duomo di Siena", 43.3177, 11.3286}
        },
        8, 2
    });

    vans.push_back({
        14, "GLS", "Valentina Rizzo", "+39 320 100 0014", "10:00", "12:00",
        {
            {"Taverne d'Arbia", 43.2826, 11.3891},
            {"Viale Toselli", 43.3160, 11.3580},
            {"Due Ponti", 43.3095, 11.3510}
        },
        10, 5
    });

    vans.push_back({
        15, "GLS", "Giorgio Fontana", "+39 320 100 0015", "12:00", "14:00",
        {
            {"University of Siena", 43.3179, 11.3326},
            {"Piazza del Campo", 43.3188, 11.3308},
            {"Porta San Marco", 43.3137, 11.3233}
        },
        9, 3
    });

    vans.push_back({
        16, "GLS", "Martina Costa", "+39 320 100 0016", "14:00", "16:00",
        {
            {"Scacciapensieri", 43.3390, 11.3320},
            {"San Miniato", 43.3452, 11.3261},
            {"Siena Train Station", 43.3315, 11.3221}
        },
        12, 8
    });

    // Leopard Courier - 4 vans
    vans.push_back({
        17, "Leopard Courier", "Federico Serra", "+39 320 100 0017", "08:30", "10:30",
        {
            {"Isola d'Arbia", 43.2792, 11.3706},
            {"Taverne d'Arbia", 43.2826, 11.3891},
            {"Due Ponti", 43.3095, 11.3510}
        },
        10, 4
    });

    vans.push_back({
        18, "Leopard Courier", "Silvia Martini", "+39 320 100 0018", "10:30", "12:30",
        {
            {"Fortezza Medicea", 43.3235, 11.3236},
            {"Antiporto", 43.3288, 11.3199},
            {"Acquacalda", 43.3382, 11.3045}
        },
        8, 1
    });

    vans.push_back({
        19, "Leopard Courier", "Nicola Barbieri", "+39 320 100 0019", "12:30", "14:30",
        {
            {"Porta Romana", 43.3121, 11.3392},
            {"University of Siena", 43.3179, 11.3326},
            {"Piazza del Campo", 43.3188, 11.3308}
        },
        11, 6
    });

    vans.push_back({
        20, "Leopard Courier", "Laura De Luca", "+39 320 100 0020", "14:30", "16:30",
        {
            {"Costalpino", 43.3000, 11.2900},
            {"Porta San Marco", 43.3137, 11.3233},
            {"Duomo di Siena", 43.3177, 11.3286}
        },
        9, 2
    });

    return vans;
}

PickupRequest createSamplePickupRequest() {
    return {
        101,
        "Customer 1",
        "+39 333 123 4567",
        "customer@example.com",
        "Via Roma 10, Siena",
        "Customer to Customer",
        {"Customer Pickup Point near Piazza del Campo", 43.3205, 11.3315},
        {"Customer Drop-off Point near Siena Station", 43.3270, 11.3180},
        2,
        "11:15",
        1.0,
        1.0,
        false,
        true,
        true
    };
}
#include <iostream>
#include <string>
using namespace std;

double masofaKiritish() {
    double m;
    cout << "Masofa (km): ";
    cin >> m;
    while (m <= 0 || m > 50) {
        if (m <= 0)
            cout << "Masofa 0 dan katta bo'lishi kerak. Qayta kiriting: ";
        else
            cout << "Masofa limiti 50 km. Qayta kiriting: ";
        cin >> m;
    }
    return m;
}

double umumiyOgirlikHisobla() {
    int n;
    cout << "Mahsulotlar soni: ";
    cin >> n;
    while (n < 1) {
        cout << "Kamida 1 ta bo'lishi kerak. Qayta kiriting: ";
        cin >> n;
    }

    double jami = 0, w;
    for (int i = 1; i <= n; i++) {
        cout << i << "-mahsulot og'irligi (kg): ";
        cin >> w;
        while (w <= 0) {
            cout << "Og'irlik 0 dan katta bo'lsin. Qayta kiriting: ";
            cin >> w;
        }
        jami += w;
    }
    return jami;
}

double asosiyNarxHisobla(double masofa, double ogirlik, int tezkor) {
    double narx = masofa * 2500;

    if (ogirlik <= 5) {
        narx += 0;
    } else if (ogirlik <= 15) {
        narx += ogirlik * 2000;
    } else {
        narx += ogirlik * 3500 + 15000;
    }

    if (tezkor == 1) {
        narx *= 1.25;
    }
    return narx;
}

double promokodChegirma(string promo, double asosiy) {
    if (promo == "START10") {
        return asosiy * 0.10;
    } else if (promo == "VIP20") {
        if (asosiy > 60000) {
            return asosiy * 0.20;
        } else {
            cout << "Eslatma: VIP20 faqat 60 000 so'mdan yuqori buyurtmada ishlaydi.\n";
            return 0;
        }
    }
    return 0;
}

double bonusChegirma(double bonus, double qoldiq) {
    double maxBonus = qoldiq * 0.30;
    if (bonus > maxBonus) {
        cout << "Eslatma: Bonus ko'pi bilan 30% (" << maxBonus << " so'm) qo'llanildi.\n";
        return maxBonus;
    }
    return bonus;
}

void chekVaHolatChiqar(int raqam, double masofa, double ogirlik, int tezkor,
                       string promo, double asosiy, double promoCheg,
                       double bonusCheg, double jami) {
    cout << "\n--- CHEK #" << raqam << " ---\n";
    cout << "Masofa: " << masofa << " km, Og'irlik: " << ogirlik << " kg\n";
    cout << "Tezkor: " << (tezkor == 1 ? "Ha" : "Yo'q") << ", Promo: " << promo << "\n";
    cout << "Asosiy: " << asosiy << " so'm\n";
    cout << "Promo: -" << promoCheg << " so'm\n";
    cout << "Bonus: -" << bonusCheg << " so'm\n";
    cout << "JAMI: " << jami << " so'm\n";
    cout << "Holat: Qabul qilindi -> Qadoqlandi -> Kuryer yo'lda -> Yetkazildi\n\n";
}

int main() {
    int buyurtmalarSoni = 0;
    double kunlikTushum = 0;
    int davom;

    do {
        double masofa = masofaKiritish();
        double ogirlik = umumiyOgirlikHisobla();

        if (ogirlik > 30) {
            cout << "Kechirasiz! Umumiy og'irlik " << ogirlik
                 << " kg (limit: 30 kg). Buyurtma bekor qilindi.\n";
        } else {
            int tezkor;
            cout << "Tezkor yetkazish (1 - Ha, 0 - Yo'q): ";
            cin >> tezkor;

            string promo;
            cout << "Promokod (START10, VIP20, YOQ): ";
            cin >> promo;

            double bonus;
            cout << "Bonus (so'mda): ";
            cin >> bonus;

            double asosiy = asosiyNarxHisobla(masofa, ogirlik, tezkor);
            double promoCheg = promokodChegirma(promo, asosiy);
            double qoldiq = asosiy - promoCheg;
            double bonusCheg = bonusChegirma(bonus, qoldiq);
            double jami = qoldiq - bonusCheg;

            buyurtmalarSoni++;
            kunlikTushum += jami;

            chekVaHolatChiqar(buyurtmalarSoni, masofa, ogirlik, tezkor,
                              promo, asosiy, promoCheg, bonusCheg, jami);
        }

        cout << "Yana buyurtma kiritasizmi? (1 - Ha, 0 - Yo'q): ";
        cin >> davom;
    } while (davom == 1);

    cout << "\nJami buyurtmalar: " << buyurtmalarSoni << "\n";
    cout << "Kunlik umumiy tushum: " << kunlikTushum << " so'm\n";

    return 0;
}

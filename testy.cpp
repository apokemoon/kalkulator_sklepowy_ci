// Testy jednostkowe kalkulatora sklepowego (doctest).
// Na wersji 1.0 wszystkie przechodza; pokrycie kalkulator.cpp: linie 100%, galezie 96%.
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include <cstdio>
#include <fstream>
#include <string>
#include <vector>

#include "kalkulator.h"

// ------------------------------------------------ przypadki testowe ze specyfikacji
TEST_CASE("TC-1: 12,50 + 7,30 = 19,80 zl") {
    Grosze wynik = 0;
    CHECK(oblicz(1250, '+', 730, wynik) == StatusDzialania::Poprawne);
    CHECK(wynik == 1980);
    CHECK(formatujKwote(wynik) == "19,80 zl");
}

TEST_CASE("TC-2: kropka zamiast przecinka jest odrzucana") {
    CHECK_FALSE(parsujKwote("12.50").poprawny);
}

TEST_CASE("TC-3: 1,25 / 2 = 0,63 zl (zaokraglenie polowkowe w gore)") {
    Grosze wynik = 0;
    CHECK(oblicz(125, '/', 200, wynik) == StatusDzialania::Poprawne);
    CHECK(wynik == 63);
}

TEST_CASE("TC-4: dzielenie przez zero") {
    Grosze wynik = 777;
    CHECK(oblicz(1000, '/', 0, wynik) == StatusDzialania::DzieleniePrzezZero);
    CHECK(wynik == 777);
}

TEST_CASE("TC-5: 10% od 80,00 zl") {
    WynikProcentu wynik;
    REQUIRE(obliczProcent(8000, 1000, wynik));
    CHECK(wynik.wartoscProcentu == 800);
    CHECK(wynik.poObnizce == 7200);
    CHECK(wynik.poPodwyzce == 8800);
}

TEST_CASE("TC-6: 15% od 19,99 zl") {
    WynikProcentu wynik;
    REQUIRE(obliczProcent(1999, 1500, wynik));
    CHECK(wynik.wartoscProcentu == 300);
    CHECK(wynik.poObnizce == 1699);
    CHECK(wynik.poPodwyzce == 2299);
}

TEST_CASE("TC-7: liczenie szuflady - przyklad referencyjny") {
    const SumySzuflady sumy = sumujSzuflade({0, 2, 5, 8, 12, 9, 7, 15, 23, 10, 14, 20, 6, 11, 17});
    CHECK(sumy.banknoty == 163000);
    CHECK(sumy.bilon == 9849);
    CHECK(sumy.razem == 172849);
    CHECK(formatujKwote(sumy.razem) == "1 728,49 zl");
}

TEST_CASE("TC-8: pusta szuflada") {
    const SumySzuflady sumy = sumujSzuflade(std::vector<long long>(15, 0));
    CHECK(sumy.razem == 0);
    CHECK(formatujKwote(sumy.razem) == "0,00 zl");
}

TEST_CASE("TC-9: 9999 monet 1 gr") {
    std::vector<long long> sztuki(15, 0);
    sztuki[14] = 9999;
    CHECK(czyPoprawnaLiczbaSztuk(9999));
    CHECK(sumujSzuflade(sztuki).razem == 9999);
}

TEST_CASE("TC-10: poprawka nominalu 20 zl") {
    std::vector<long long> sztuki = {0, 2, 5, 8, 12, 9, 7, 15, 23, 10, 14, 20, 6, 11, 17};
    sztuki[4] = 10;
    const SumySzuflady sumy = sumujSzuflade(sztuki);
    CHECK(sumy.banknoty == 159000);
    CHECK(sumy.razem == 168849);
}

TEST_CASE("TC-11: bledna liczba sztuk") {
    long long liczba = 0;
    CHECK_FALSE(czyPoprawnaLiczbaSztuk(-1));
    CHECK_FALSE(czyPoprawnaLiczbaSztuk(10000));
    CHECK_FALSE(parsujLiczbeCalkowita("2,5", liczba));
    CHECK_FALSE(parsujLiczbeCalkowita("abc", liczba));
}

TEST_CASE("TC-12 - TC-15: cena brutto") {
    CHECK(cenaBrutto(1000, 23) == 1230);
    CHECK(cenaBrutto(390, 8) == 421);
    CHECK(cenaBrutto(99, 5) == 104);
    CHECK(cenaBrutto(325, 0) == 325);
}

TEST_CASE("TC-16: niedozwolona stawka VAT") {
    CHECK(czyDozwolonaStawkaVat(23));
    CHECK(czyDozwolonaStawkaVat(8));
    CHECK(czyDozwolonaStawkaVat(5));
    CHECK(czyDozwolonaStawkaVat(0));
    CHECK_FALSE(czyDozwolonaStawkaVat(7));
}

TEST_CASE("TC-17: zbyt wiele miejsc po przecinku") {
    CHECK_FALSE(parsujKwote("12,505").poprawny);
}

// ---------------------------------------------------------- testy spoza specyfikacji
TEST_CASE("BR-5: granica dolna liczby sztuk") {
    CHECK(czyPoprawnaLiczbaSztuk(0));
}

TEST_CASE("UC-8, BR-2: poprawne zapisy kwoty") {
    CHECK(parsujKwote("12").kwota == 1200);
    CHECK(parsujKwote("12,50").kwota == 1250);
    CHECK(parsujKwote("1,5").kwota == 150);
    CHECK(parsujKwote("0,05").kwota == 5);
    CHECK(parsujKwote("999999999,99").kwota == KWOTA_MAKS);
}

TEST_CASE("UC-8: bledne zapisy kwoty") {
    CHECK_FALSE(parsujKwote("").poprawny);
    CHECK_FALSE(parsujKwote("-5").poprawny);
    CHECK_FALSE(parsujKwote("abc").poprawny);
    CHECK_FALSE(parsujKwote(",50").poprawny);
    CHECK_FALSE(parsujKwote("12,").poprawny);
    CHECK_FALSE(parsujKwote("1,2,3").poprawny);
    CHECK_FALSE(parsujKwote("1000000000").poprawny);
}

TEST_CASE("UC-1, UC-6: liczby calkowite") {
    long long liczba = 0;
    CHECK(parsujLiczbeCalkowita("23", liczba));
    CHECK(liczba == 23);
    CHECK(parsujLiczbeCalkowita("-1", liczba));
    CHECK(liczba == -1);
    CHECK_FALSE(parsujLiczbeCalkowita("", liczba));
    CHECK_FALSE(parsujLiczbeCalkowita("-", liczba));
    CHECK_FALSE(parsujLiczbeCalkowita("1234567890", liczba));
}

TEST_CASE("BR-1: formatowanie kwot") {
    CHECK(formatujKwote(5) == "0,05 zl");
    CHECK(formatujKwote(-50) == "-0,50 zl");
    CHECK(formatujKwote(100000000) == "1 000 000,00 zl");
    CHECK(formatujKwote(KWOTA_MAKS) == "999 999 999,99 zl");
}

TEST_CASE("zaokraglijPolowkowoWGore: przyklady z kontraktu") {
    CHECK(zaokraglijPolowkowoWGore(4, 10) == 0);
    CHECK(zaokraglijPolowkowoWGore(5, 10) == 1);
    CHECK(zaokraglijPolowkowoWGore(-5, 10) == -1);
    CHECK(zaokraglijPolowkowoWGore(-4, 10) == 0);
}

TEST_CASE("oblicz: dzielenie wyniku ujemnego (kontrakt zaokraglenia)") {
    Grosze wynik = 0;
    CHECK(oblicz(-125, '/', 200, wynik) == StatusDzialania::Poprawne);
    CHECK(wynik == -63);
}

TEST_CASE("parsujLiczbeCalkowita: zapisy spoza kontraktu") {
    long long liczba = 5;
    CHECK_FALSE(parsujLiczbeCalkowita("+5", liczba));
    CHECK_FALSE(parsujLiczbeCalkowita(" 5", liczba));
    CHECK(liczba == 5);
    CHECK(parsujLiczbeCalkowita("0009999", liczba));
    CHECK(liczba == 9999);
}

TEST_CASE("sumujSzuflade: krotszy wektor") {
    CHECK(sumujSzuflade({1, 1}).razem == 70000);
}

TEST_CASE("UC-2: odejmowanie i mnozenie") {
    Grosze wynik = 0;
    CHECK(oblicz(100, '-', 225, wynik) == StatusDzialania::Poprawne);
    CHECK(wynik == -125);
    CHECK(oblicz(250, '*', 99, wynik) == StatusDzialania::Poprawne);
    CHECK(wynik == 248);
}

TEST_CASE("UC-2: dzialania bledne i zbyt duze kwoty") {
    Grosze wynik = 0;
    CHECK(oblicz(100, 'x', 100, wynik) == StatusDzialania::NieznaneDzialanie);
    CHECK(oblicz(KWOTA_MAKS, '+', 1, wynik) == StatusDzialania::ZbytDuzaKwota);
    CHECK(oblicz(KWOTA_MAKS + 1, '-', 1, wynik) == StatusDzialania::ZbytDuzaKwota);
    CHECK(oblicz(KWOTA_MAKS, '*', KWOTA_MAKS, wynik) == StatusDzialania::ZbytDuzaKwota);
    CHECK(oblicz(-100, '/', -200, wynik) == StatusDzialania::Poprawne);
    CHECK(wynik == 50);
}

TEST_CASE("UC-3: procent zbyt duzy") {
    WynikProcentu wynik;
    CHECK_FALSE(obliczProcent(KWOTA_MAKS, KWOTA_MAKS, wynik));
    CHECK_FALSE(obliczProcent(KWOTA_MAKS, 1000, wynik));
}

TEST_CASE("UC-4: nominaly i banknoty") {
    CHECK(nominaly().size() == 15);
    CHECK(czyBanknot(1000));
    CHECK_FALSE(czyBanknot(500));
}

TEST_CASE("UC-7: zapis raportu dnia") {
    const std::string nazwa = "test_raport_dnia.txt";
    std::remove(nazwa.c_str());
    REQUIRE(zapiszRaport(nazwa, "2026-10-14", {163000, 9849, 172849}));
    std::ifstream plik(nazwa);
    std::string linia;
    std::getline(plik, linia);
    CHECK(linia == "2026-10-14;1 630,00 zl;98,49 zl;1 728,49 zl");
    plik.close();
    std::remove(nazwa.c_str());
    CHECK_FALSE(zapiszRaport("brak_katalogu/raport.txt", "2026-10-14", {0, 0, 0}));
}

TEST_CASE("obliczReszte: wydawanie reszty i niedoplata") {
    CHECK(obliczReszte(2000, 1550) == 450);
    CHECK(obliczReszte(1550, 1550) == 0);
    CHECK(obliczReszte(1000, 1550) == -1);
}

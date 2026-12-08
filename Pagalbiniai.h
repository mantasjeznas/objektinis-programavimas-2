/**
 * @file Pagalbiniai.h
 * @brief Pagalbiniu ivedimo ir atsitiktiniu pazymiu funkciju deklaracijos.
 */

#ifndef PAGALBINIAI_H
#define PAGALBINIAI_H

/**
 * @brief Nuskaito sveika skaiciu is ivedimo, kol verte tinkama.
 * @return Ivestas skaicius.
 */
int skaicius_input();
/**
 * @brief Nuskaito pazymi ir tikrina, kad jis butu nuo 0 iki 10.
 * @return Pazymys nuo 0 iki 10.
 */
int pazymio_apribojimas();
/**
 * @brief Ignoruoja likusia ivedimo eilute iki naujos eilutes.
 */
void ignoruoti_eilute();
/**
 * @brief Sugeneruoja atsitiktini pazymi nuo 0 iki 10.
 * @return Atsitiktinis pazymys.
 */
int random_pazymys();
/**
 * @brief Praso pasirinkimo, kol ivedamas skaicius is intervalo [nuo, iki].
 * @param nuo Maziausia leistina verte.
 * @param iki Didziausia leistina verte.
 * @return Pasirinktas skaicius is intervalo.
 */
int pasirinkimas_tarp(int nuo, int iki);

#endif

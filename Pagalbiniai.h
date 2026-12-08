/**
 * @file Pagalbiniai.h
 * @brief Pagalbinių įvedimo ir atsitiktinių pažymių funkcijų deklaracijos.
 */

#ifndef PAGALBINIAI_H
#define PAGALBINIAI_H

/**
 * @brief Nuskaito sveiką skaičių iš įvedimo, kol vertė tinkama.
 * @return Įvestas skaičius.
 */
int skaicius_input();
/**
 * @brief Nuskaito pažymį ir tikrina, kad jis būtų nuo 0 iki 10.
 * @return Pažymys nuo 0 iki 10.
 */
int pazymio_apribojimas();
/**
 * @brief Ignoruoja likusią įvedimo eilutę iki naujos eilutės.
 */
void ignoruoti_eilute();
/**
 * @brief Sugeneruoja atsitiktinį pažymį nuo 0 iki 10.
 * @return Atsitiktinis pažymys.
 */
int random_pazymys();
/**
 * @brief Prašo pasirinkimo, kol įvedamas skaičius iš intervalo [nuo, iki].
 * @param nuo Mažiausia leistina vertė.
 * @param iki Didžiausia leistina vertė.
 * @return Pasirinktas skaičius iš intervalo.
 */
int pasirinkimas_tarp(int nuo, int iki);

#endif

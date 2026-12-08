/**
 * @file Zmogus.h
 * @brief Abstrakčios bazinės klasės Zmogus aprašymas.
 */

#ifndef ZMOGUS_H
#define ZMOGUS_H

#include <string>
#include <iostream>
#include <utility>

/**
 * @brief Abstrakti bazinė klasė žmogui aprašyti.
 */
class Zmogus {
protected:
    /**
     * @var vardas_
     * @brief Žmogaus vardas.
     */
    /**
     * @var pavarde_
     * @brief Žmogaus pavardė.
     */
    std::string vardas_, pavarde_;

public:
    /**
     * @brief Numatytasis konstruktorius, vardas ir pavardė paliekami tušti.
     */
    Zmogus() : vardas_(""), pavarde_("") {}

    /**
     * @brief Konstruktorius su vardu ir pavarde.
     * @param v Vardas.
     * @param p Pavardė.
     */
    Zmogus(const std::string &v, const std::string &p)
        : vardas_(v), pavarde_(p) {}

    /**
     * @brief Kopijavimo konstruktorius.
     * @param kitas Kopijuojamas objektas.
     */
    Zmogus(const Zmogus &kitas)
        : vardas_(kitas.vardas_), pavarde_(kitas.pavarde_) {}

    /**
     * @brief Perkėlimo konstruktorius.
     * @param kitas Objektas, iš kurio perkeliami duomenys.
     */
    Zmogus(Zmogus &&kitas) noexcept
        : vardas_(std::move(kitas.vardas_)), pavarde_(std::move(kitas.pavarde_)) {}

    /**
     * @brief Kopijavimo priskyrimo operatorius.
     * @param kitas Kopijuojamas objektas.
     * @return Nuoroda į šį objektą.
     */
    Zmogus &operator=(const Zmogus &kitas){
        if (this != &kitas){
            vardas_ = kitas.vardas_;
            pavarde_ = kitas.pavarde_;
        }
        return *this;
    }

    /**
     * @brief Perkėlimo priskyrimo operatorius.
     * @param kitas Objektas, iš kurio perkeliami duomenys.
     * @return Nuoroda į šį objektą.
     */
    Zmogus &operator=(Zmogus &&kitas) noexcept{
        if (this != &kitas){
            vardas_ = std::move(kitas.vardas_);
            pavarde_ = std::move(kitas.pavarde_);
        }
        return *this;
    }

    /**
     * @brief Virtualus destruktorius.
     */
    virtual ~Zmogus(){}

    /**
     * @brief Grąžina vardą.
     * @return Nuoroda į vardą.
     */
    const std::string &vardas() const { return vardas_; }
    /**
     * @brief Grąžina pavardę.
     * @return Nuoroda į pavardę.
     */
    const std::string &pavarde() const { return pavarde_; }

    /**
     * @brief Išveda objekto duomenis į srautą.
     * @param out Srautas, į kurį rašoma.
     */
    virtual void spausdinti(std::ostream &out) const = 0;
};

#endif

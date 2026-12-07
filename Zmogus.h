/**
 * @file Zmogus.h
 * @brief Abstrakcios bazines klases Zmogus aprasymas.
 */

#ifndef ZMOGUS_H
#define ZMOGUS_H

#include <string>
#include <iostream>
#include <utility>

/**
 * @brief Abstrakti bazine klase zmogui aprasyti.
 */
class Zmogus {
protected:
    /**
     * @var vardas_
     * @brief Zmogaus vardas.
     */
    /**
     * @var pavarde_
     * @brief Zmogaus pavarde.
     */
    std::string vardas_, pavarde_;

public:
    /**
     * @brief Numatytasis konstruktorius, vardas ir pavarde paliekami tusti.
     */
    Zmogus() : vardas_(""), pavarde_("") {}

    /**
     * @brief Konstruktorius su vardu ir pavarde.
     * @param v Vardas.
     * @param p Pavarde.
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
     * @brief Perkelimo konstruktorius.
     * @param kitas Objektas, is kurio perkeliami duomenys.
     */
    Zmogus(Zmogus &&kitas) noexcept
        : vardas_(std::move(kitas.vardas_)), pavarde_(std::move(kitas.pavarde_)) {}

    /**
     * @brief Kopijavimo priskyrimo operatorius.
     * @param kitas Kopijuojamas objektas.
     * @return Nuoroda i si objekta.
     */
    Zmogus &operator=(const Zmogus &kitas){
        if (this != &kitas){
            vardas_ = kitas.vardas_;
            pavarde_ = kitas.pavarde_;
        }
        return *this;
    }

    /**
     * @brief Perkelimo priskyrimo operatorius.
     * @param kitas Objektas, is kurio perkeliami duomenys.
     * @return Nuoroda i si objekta.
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
     * @brief Grazina varda.
     * @return Nuoroda i varda.
     */
    const std::string &vardas() const { return vardas_; }
    /**
     * @brief Grazina pavarde.
     * @return Nuoroda i pavarde.
     */
    const std::string &pavarde() const { return pavarde_; }

    /**
     * @brief Isveda objekto duomenis i srauta.
     * @param out Srautas, i kuri rasoma.
     */
    virtual void spausdinti(std::ostream &out) const = 0;
};

#endif

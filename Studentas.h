/**
 * @file Studentas.h
 * @brief Isvestines klases studentas ir pagalbiniu funkciju aprasymas.
 */

#ifndef STUDENTAS_H
#define STUDENTAS_H

#include <string>
#include <vector>
#include <list>
#include <iterator>
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <stdexcept>
#include <utility>
#include <sstream>
#include "Zmogus.h"
#include "Pagalbiniai.h"

/**
 * @brief Isvestine klase studento duomenims ir pazymiams saugoti.
 * @tparam Pazymiai Pazymiu konteinerio tipas.
 */
template <class Pazymiai>
class studentas : public Zmogus {
private:
    /**
     * @brief Semestro pazymiai.
     */
    Pazymiai paz_;
    /**
     * @brief Egzamino pazymys.
     */
    int egz_;
    /**
     * @brief Esamu studentas objektu skaicius.
     */
    inline static int kiekis_ = 0;

public:
    /**
     * @brief Numatytasis konstruktorius, pazymiai tusti, egzaminas 0.
     */
    studentas() : Zmogus(), paz_(), egz_(0) { kiekis_++; }

    /**
     * @brief Konstruktorius su vardu, pavarde, pazymiais ir egzaminu.
     * @param v Vardas.
     * @param p Pavarde.
     * @param pz Semestro pazymiai.
     * @param e Egzamino pazymys.
     */
    studentas(const std::string &v, const std::string &p, const Pazymiai &pz, int e)
        : Zmogus(v, p), paz_(pz), egz_(e) { kiekis_++; }

    /**
     * @brief Konstruktorius, nuskaitantis duomenis is srauto.
     * @param is Srautas, is kurio skaitoma.
     */
    studentas(std::istream &is) : Zmogus(), paz_(), egz_(0) {
        nuskaityti(is);
        kiekis_++;
    }

    /**
     * @brief Kopijavimo konstruktorius.
     * @param kitas Kopijuojamas objektas.
     */
    studentas(const studentas &kitas)
        : Zmogus(kitas), paz_(kitas.paz_), egz_(kitas.egz_) { kiekis_++; }

    /**
     * @brief Perkelimo konstruktorius.
     * @param kitas Objektas, is kurio perkeliami duomenys.
     */
    studentas(studentas &&kitas) noexcept
        : Zmogus(std::move(kitas)), paz_(std::move(kitas.paz_)), egz_(kitas.egz_) {
        kitas.egz_ = 0;
        kiekis_++;
    }

    /**
     * @brief Kopijavimo priskyrimo operatorius.
     * @param kitas Kopijuojamas objektas.
     * @return Nuoroda i si objekta.
     */
    studentas &operator=(const studentas &kitas){
        if (this != &kitas){
            Zmogus::operator=(kitas);
            paz_ = kitas.paz_;
            egz_ = kitas.egz_;
        }
        return *this;
    }

    /**
     * @brief Perkelimo priskyrimo operatorius.
     * @param kitas Objektas, is kurio perkeliami duomenys.
     * @return Nuoroda i si objekta.
     */
    studentas &operator=(studentas &&kitas) noexcept{
        if (this != &kitas){
            Zmogus::operator=(std::move(kitas));
            paz_ = std::move(kitas.paz_);
            egz_ = kitas.egz_;
            kitas.egz_ = 0;
        }
        return *this;
    }

    /**
     * @brief Destruktorius, mazina objektu skaitikli.
     */
    ~studentas(){
        vardas_.clear();
        pavarde_.clear();
        paz_.clear();
        egz_ = 0;
        kiekis_--;
    }

    /**
     * @brief Grazina esamu studentas objektu skaiciu.
     * @return Objektu skaicius.
     */
    static int objektu_kiekis() { return kiekis_; }

    /**
     * @brief Grazina semestro pazymius.
     * @return Pazymiu konteinerio nuoroda.
     */
    const Pazymiai &pazymiai() const { return paz_; }
    /**
     * @brief Grazina egzamino pazymi.
     * @return Egzamino pazymys.
     */
    int egz() const { return egz_; }

    /**
     * @brief Patikrina, ar studentas neturi duomenu.
     * @return true, jei vardas, pavarde ir pazymiai tusti, o egzaminas 0.
     */
    bool tuscias() const { return vardas_.empty() && pavarde_.empty() && paz_.empty() && egz_ == 0; }

    /**
     * @brief Apskaiciuoja semestro pazymiu vidurki.
     * @return Vidurkis arba 0, jei pazymiu nera.
     */
    double vidurkis() const{
        if (paz_.empty()) return 0;
        double suma = 0;
        for (int p : paz_){
            suma += p;
        }
        return suma / paz_.size();
    }

    /**
     * @brief Apskaiciuoja semestro pazymiu mediana.
     * @return Mediana arba 0, jei pazymiu nera.
     */
    double mediana() const{
        if (paz_.empty()) return 0;
        std::vector<int> laikinas(paz_.begin(), paz_.end());
        std::sort(laikinas.begin(), laikinas.end());
        int n = laikinas.size();
        if (n % 2 == 1) return laikinas[n / 2];
        return (laikinas[n / 2 - 1] + laikinas[n / 2]) / 2.0;
    }

    /**
     * @brief Apskaiciuoja galutini bala (0.4 * pazymiai + 0.6 * egzaminas).
     * @param ar_mediana true - skaiciuoti pagal mediana, false - pagal vidurki.
     * @return Galutinis balas.
     */
    double galutinis(bool ar_mediana) const{
        if (ar_mediana) return 0.4 * mediana() + 0.6 * egz_;
        return 0.4 * vidurkis() + 0.6 * egz_;
    }

    /**
     * @brief Nuskaito vieno studento eilute is srauto.
     * @param is Srautas, is kurio skaitoma.
     * @return true, jei eilute nuskaityta sekmingai.
     */
    bool nuskaityti(std::istream &is){
        vardas_ = "";
        pavarde_ = "";
        paz_.clear();
        egz_ = 0;
        std::string eilute;
        if (!std::getline(is, eilute)) return false;
        std::istringstream ss(eilute);
        if (!(ss >> pavarde_ >> vardas_)){
            vardas_ = "";
            pavarde_ = "";
            paz_.clear();
            egz_ = 0;
            return false;
        }
        int x;
        bool blogas = false;
        while (ss >> x){
            if (x < 0 || x > 10){
                blogas = true;
                break;
            }
            paz_.push_back(x);
        }
        if (blogas || !ss.eof() || paz_.empty()){
            vardas_ = "";
            pavarde_ = "";
            paz_.clear();
            egz_ = 0;
            return false;
        }
        egz_ = paz_.back();
        paz_.pop_back();
        return true;
    }

    /**
     * @brief Iveda studento duomenis is klaviaturos.
     */
    void ivesti(){
        paz_.clear();
        std::cout<<"Iveskite per tarpa studento varda ir pavarde: ";
        std::cin>>vardas_>>pavarde_;
        ignoruoti_eilute();

        std::cout << "1 - pazymius vesti ranka, 2 - generuoti atsitiktinai: ";
        int rezimas = skaicius_input();
        while (rezimas != 1 && rezimas != 2) {
            std::cout << "Klaida. Iveskite 1 arba 2: ";
            rezimas = skaicius_input();
        }
        ignoruoti_eilute();

        std::cout<<"Iveskite semestro paz. kieki: ";

        if (rezimas == 2){
            int k = skaicius_input();
            while (k < 0){
                std::cout << "Pazymiu kiekis negali buti neigiamas!\n";
                std::cout<<"Iveskite semestro paz. kieki: ";
                k = skaicius_input();
            }
            for (int i = 0; i < k; i++){
                paz_.push_back(random_pazymys());
            }
            egz_ = random_pazymys();
            ignoruoti_eilute();
        } else{
            std::string ivedimas;
            getline(std::cin, ivedimas);

            if (ivedimas.empty()){
                int i = 0;
                while(true){
                    std::cout << "Iveskite " << i + 1 << " paz: ";
                    getline(std::cin, ivedimas);
                    if (ivedimas.empty()) break;
                    try{
                        std::size_t pos = 0;
                        int paz = std::stoi(ivedimas, &pos);
                        if (ivedimas.find_first_not_of(" \t\r", pos) != std::string::npos){
                            std::cout << "Klaida. Iveskite skaiciu\n";
                            continue;
                        }
                        if (paz < 0 || paz > 10){
                            std::cout << "Pazymys turi buti nuo 0 iki 10\n";
                            continue;
                        }
                        paz_.push_back(paz);
                        i++;
                    } catch(const std::exception&){
                        std::cout << "Klaida. Iveskite skaiciu\n";
                    }
                }
            } else{
                int k;
                try{
                    std::size_t pos = 0;
                    k = std::stoi(ivedimas, &pos);
                    if (ivedimas.find_first_not_of(" \t\r", pos) != std::string::npos){
                        k = -1;
                    }
                } catch (const std::exception&){
                    k = -1;
                }
                while (k < 0){
                    std::cout << "Bloga ivestis. Iveskite semestro paz. kieki: ";
                    k = skaicius_input();
                    ignoruoti_eilute();
                }
                for (int i = 0; i < k; i++){
                    std::cout << "Iveskite " << i + 1 << " paz: ";
                    paz_.push_back(pazymio_apribojimas());
                }
                if (k > 0) ignoruoti_eilute();
            }

            std::cout<<"Iveskite semestro Egzamino paz.: ";
            egz_ = pazymio_apribojimas();
            ignoruoti_eilute();
        }
    }

    /**
     * @brief Isveda studenta lenteleje su galutiniu balu.
     * @param out Srautas, i kuri rasoma.
     * @param balo_tipas 1 - vidurkis, 2 - mediana, kitas - abu.
     * @param pavardes_ilgis Stulpelio plotis pavardei.
     * @param vardo_ilgis Stulpelio plotis vardui.
     */
    void isvesti(std::ostream &out, int balo_tipas, int pavardes_ilgis, int vardo_ilgis) const{
        out << std::left << std::setw(pavardes_ilgis) << pavarde_
            << std::setw(vardo_ilgis) << vardas_
            << std::fixed << std::setprecision(2);

        if (balo_tipas == 1) out << galutinis(false) << "\n";
        else if (balo_tipas == 2) out << galutinis(true) << "\n";
        else out << std::setw(18) << galutinis(false) << galutinis(true) << "\n";
    }

    /**
     * @brief Isveda pavarde, varda, pazymius ir egzamina i srauta.
     * @param out Srautas, i kuri rasoma.
     */
    void spausdinti(std::ostream &out) const override{
        out << pavarde_ << ' ' << vardas_;
        for (int p : paz_){
            out << ' ' << p;
        }
        out << ' ' << egz_;
    }
};

/**
 * @brief Isveda studenta i srauta.
 * @tparam Pazymiai Pazymiu konteinerio tipas.
 * @param out Srautas, i kuri rasoma.
 * @param s Isvedamas studentas.
 * @return Nuoroda i srauta out.
 */
template <class Pazymiai>
std::ostream &operator<<(std::ostream &out, const studentas<Pazymiai> &s){
    s.spausdinti(out);
    return out;
}

/**
 * @brief Nuskaito studenta is srauto (is cin - ivesti(), kitu atveju - nuskaityti()).
 * @tparam Pazymiai Pazymiu konteinerio tipas.
 * @param is Srautas, is kurio skaitoma.
 * @param s Objektas, i kuri irasomi duomenys.
 * @return Nuoroda i srauta is.
 */
template <class Pazymiai>
std::istream &operator>>(std::istream &is, studentas<Pazymiai> &s){
    if (&is == &std::cin){
        s.ivesti();
        return is;
    }
    if (!s.nuskaityti(is)) is.setstate(std::ios::failbit);
    return is;
}

/**
 * @brief Isveda studenta i srauta per isvesti().
 * @tparam Pazymiai Pazymiu konteinerio tipas.
 * @param out Srautas, i kuri rasoma.
 * @param A Isvedamas studentas.
 * @param balo_tipas 1 - vidurkis, 2 - mediana, kitas - abu.
 * @param pavardes_ilgis Stulpelio plotis pavardei.
 * @param vardo_ilgis Stulpelio plotis vardui.
 */
template <class Pazymiai>
void isvesti_studenta(std::ostream &out, const studentas<Pazymiai> &A, int balo_tipas, int pavardes_ilgis, int vardo_ilgis){
    A.isvesti(out, balo_tipas, pavardes_ilgis, vardo_ilgis);
}

/**
 * @brief Lygina studentus pagal pavarde, tada pagal varda.
 * @tparam Pazymiai Pazymiu konteinerio tipas.
 * @param a Pirmas studentas.
 * @param b Antras studentas.
 * @return true, jei a eina pries b.
 */
template <class Pazymiai>
bool pagal_pavarde(const studentas<Pazymiai> &a, const studentas<Pazymiai> &b){
    if (a.pavarde() == b.pavarde()) return a.vardas() < b.vardas();
    return a.pavarde() < b.pavarde();
}

/**
 * @brief Lygina studentus pagal varda, tada pagal pavarde.
 * @tparam Pazymiai Pazymiu konteinerio tipas.
 * @param a Pirmas studentas.
 * @param b Antras studentas.
 * @return true, jei a eina pries b.
 */
template <class Pazymiai>
bool pagal_varda(const studentas<Pazymiai> &a, const studentas<Pazymiai> &b){
    if (a.vardas() == b.vardas()) return a.pavarde() < b.pavarde();
    return a.vardas() < b.vardas();
}

/**
 * @brief Lygina studentus mazejancia galutinio balo (vidurkis) tvarka.
 * @tparam Pazymiai Pazymiu konteinerio tipas.
 * @param a Pirmas studentas.
 * @param b Antras studentas.
 * @return true, jei a eina pries b.
 */
template <class Pazymiai>
bool pagal_vidurki_mazejant(const studentas<Pazymiai> &a, const studentas<Pazymiai> &b){
    if (a.galutinis(false) == b.galutinis(false)) return pagal_pavarde(a, b);
    return a.galutinis(false) > b.galutinis(false);
}

/**
 * @brief Lygina studentus didejancia galutinio balo (vidurkis) tvarka.
 * @tparam Pazymiai Pazymiu konteinerio tipas.
 * @param a Pirmas studentas.
 * @param b Antras studentas.
 * @return true, jei a eina pries b.
 */
template <class Pazymiai>
bool pagal_vidurki_didejant(const studentas<Pazymiai> &a, const studentas<Pazymiai> &b){
    if (a.galutinis(false) == b.galutinis(false)) return pagal_pavarde(a, b);
    return a.galutinis(false) < b.galutinis(false);
}

/**
 * @brief Lygina studentus mazejancia galutinio balo (mediana) tvarka.
 * @tparam Pazymiai Pazymiu konteinerio tipas.
 * @param a Pirmas studentas.
 * @param b Antras studentas.
 * @return true, jei a eina pries b.
 */
template <class Pazymiai>
bool pagal_mediana_mazejant(const studentas<Pazymiai> &a, const studentas<Pazymiai> &b){
    if (a.galutinis(true) == b.galutinis(true)) return pagal_pavarde(a, b);
    return a.galutinis(true) > b.galutinis(true);
}

/**
 * @brief Lygina studentus didejancia galutinio balo (mediana) tvarka.
 * @tparam Pazymiai Pazymiu konteinerio tipas.
 * @param a Pirmas studentas.
 * @param b Antras studentas.
 * @return true, jei a eina pries b.
 */
template <class Pazymiai>
bool pagal_mediana_didejant(const studentas<Pazymiai> &a, const studentas<Pazymiai> &b){
    if (a.galutinis(true) == b.galutinis(true)) return pagal_pavarde(a, b);
    return a.galutinis(true) < b.galutinis(true);
}

/**
 * @brief Patikrina, ar studento galutinis balas pagal vidurki yra bent 5.
 * @tparam Pazymiai Pazymiu konteinerio tipas.
 * @param A Tikrinamas studentas.
 * @return true, jei galutinis >= 5.
 */
template <class Pazymiai>
bool kietiakas_vid(const studentas<Pazymiai> &A){
    return A.galutinis(false) >= 5.0;
}

/**
 * @brief Patikrina, ar studento galutinis balas pagal mediana yra bent 5.
 * @tparam Pazymiai Pazymiu konteinerio tipas.
 * @param A Tikrinamas studentas.
 * @return true, jei galutinis >= 5.
 */
template <class Pazymiai>
bool kietiakas_med(const studentas<Pazymiai> &A){
    return A.galutinis(true) >= 5.0;
}

/**
 * @brief Skirsto studentus kopijuojant i du naujus konteinerius.
 * @tparam Konteineris Studentu konteinerio tipas.
 * @param grupe Pradine studentu grupe.
 * @param vargsiukai Studentai, kuriu galutinis < 5.
 * @param kietiakai Studentai, kuriu galutinis >= 5.
 * @param ar_mediana true - skirstyti pagal mediana, false - pagal vidurki.
 */
template <class Konteineris>
void strategija1(const Konteineris &grupe, Konteineris &vargsiukai, Konteineris &kietiakai, bool ar_mediana){
    vargsiukai.clear();
    kietiakai.clear();
    for (const auto &S : grupe){
        if (S.galutinis(ar_mediana) < 5.0) vargsiukai.push_back(S);
        else kietiakai.push_back(S);
    }
}

/**
 * @brief Skirsto studentus perkeliant vargsiukus ir istrinant juos is grupes.
 * @tparam Konteineris Studentu konteinerio tipas.
 * @param grupe Pradine grupe, is kurios salinami vargsiukai.
 * @param vargsiukai Studentai, kuriu galutinis < 5.
 * @param ar_mediana true - skirstyti pagal mediana, false - pagal vidurki.
 */
template <class Konteineris>
void strategija2(Konteineris &grupe, Konteineris &vargsiukai, bool ar_mediana){
    vargsiukai.clear();
    auto it = grupe.begin();
    while (it != grupe.end()){
        if (it->galutinis(ar_mediana) < 5.0){
            vargsiukai.push_back(*it);
            it = grupe.erase(it);
        } else{
            ++it;
        }
    }
}

/**
 * @brief Vektoriaus skirstymas: rikiuoja ir vargsiukus nuima nuo galo.
 * @tparam Pazymiai Pazymiu konteinerio tipas.
 * @param grupe Pradine grupe, joje lieka kietiakai.
 * @param vargsiukai Studentai, kuriu galutinis < 5.
 * @param ar_mediana true - skirstyti pagal mediana, false - pagal vidurki.
 */
template <class Pazymiai>
void strategija2(std::vector<studentas<Pazymiai>> &grupe, std::vector<studentas<Pazymiai>> &vargsiukai, bool ar_mediana){
    vargsiukai.clear();
    if (ar_mediana) std::sort(grupe.begin(), grupe.end(), pagal_mediana_mazejant<Pazymiai>);
    else std::sort(grupe.begin(), grupe.end(), pagal_vidurki_mazejant<Pazymiai>);
    while (!grupe.empty() && grupe.back().galutinis(ar_mediana) < 5.0){
        vargsiukai.push_back(grupe.back());
        grupe.pop_back();
    }
}

/**
 * @brief Vektoriaus skirstymas su partition(): vargsiukai perkeliami is karto.
 * @tparam Pazymiai Pazymiu konteinerio tipas.
 * @param grupe Pradine grupe, joje lieka kietiakai.
 * @param vargsiukai Studentai, kuriu galutinis < 5.
 * @param ar_mediana true - skirstyti pagal mediana, false - pagal vidurki.
 */
template <class Pazymiai>
void strategija3(std::vector<studentas<Pazymiai>> &grupe, std::vector<studentas<Pazymiai>> &vargsiukai, bool ar_mediana){
    vargsiukai.clear();
    auto it = grupe.end();
    if (ar_mediana) it = std::partition(grupe.begin(), grupe.end(), kietiakas_med<Pazymiai>);
    else it = std::partition(grupe.begin(), grupe.end(), kietiakas_vid<Pazymiai>);
    std::copy(it, grupe.end(), std::back_inserter(vargsiukai));
    grupe.erase(it, grupe.end());
}

/**
 * @brief List skirstymas su splice(): vargsiukai perkeliami is karto.
 * @tparam Pazymiai Pazymiu konteinerio tipas.
 * @param grupe Pradine grupe, joje lieka kietiakai.
 * @param vargsiukai Studentai, kuriu galutinis < 5.
 * @param ar_mediana true - skirstyti pagal mediana, false - pagal vidurki.
 */
template <class Pazymiai>
void strategija3(std::list<studentas<Pazymiai>> &grupe, std::list<studentas<Pazymiai>> &vargsiukai, bool ar_mediana){
    vargsiukai.clear();
    auto it = grupe.begin();
    while (it != grupe.end()){
        auto kitas = it;
        ++kitas;
        if (it->galutinis(ar_mediana) < 5.0) vargsiukai.splice(vargsiukai.end(), grupe, it);
        it = kitas;
    }
}

/**
 * @brief Grazina vargsiukus atgal i pradine grupe.
 * @tparam Konteineris Studentu konteinerio tipas.
 * @param grupe Pradine grupe.
 * @param vargsiukai Grazinami studentai.
 */
template <class Konteineris>
void grazinti_vargsiukus(Konteineris &grupe, Konteineris &vargsiukai){
    grupe.insert(grupe.end(), vargsiukai.begin(), vargsiukai.end());
    vargsiukai.clear();
}

#endif

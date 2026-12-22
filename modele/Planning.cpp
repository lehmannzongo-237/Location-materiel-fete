#include "Planning.h"
#include "Caution.h"
#include <algorithm>

Planning::~Planning()
{
    for (Reservation* r : m_reservations) delete r;
    for (Article* a : m_articles) delete a;
}

Article* Planning::ajouterArticle(Article* a)
{
    m_articles.push_back(a);
    return a;
}


int Planning::occupation(const Article* a, int jour) const
{
    int total = 0;
    for (const Reservation* r : m_reservations)
        if (r->article == a && jour >= r->debut && jour <= r->fin)
            total += r->quantite;
    return total;
}

int Planning::disponible(const Article* a, int debut, int fin) const
{
    int pire = a->stockTotal();
    for (int j = debut; j <= fin; ++j)
        pire = std::min(pire, a->stockTotal() - occupation(a, j));
    return pire;
}

ResultatReservation Planning::reserver(Article* a, int quantite, int debut, int fin, int caution)
{
    ResultatReservation res = {0, 0, quantite};
    if (a->type() == TypeArticle::Consommable || quantite <= 0 || fin < debut)
        return res;

    int dispo = std::max(0, disponible(a, debut, fin));
    int accordee = std::min(quantite, dispo);
    res.accordee = accordee;
    res.manquant = quantite - accordee;
    if (accordee > 0) {
        Reservation* r = new Reservation{m_prochainId++, a, accordee, debut, fin, caution, false};
        m_reservations.push_back(r);
        res.id = r->id;
    }
    return res;
}

bool Planning::annuler(int idReservation)
{
    for (size_t i = 0; i < m_reservations.size(); ++i) {
        if (m_reservations[i]->id == idReservation) {
            delete m_reservations[i];
            m_reservations.erase(m_reservations.begin() + i);
            return true;
        }
    }
    return false;
}

int Planning::retourner(int idReservation, int retenue)
{
    for (Reservation* r : m_reservations) {
        if (r->id == idReservation && !r->retournee) {
            r->retournee = true;
            return std::max(0, r->caution - retenue);
        }
    }
    return -1;
}

bool Planning::vendre(Article* a, int quantite)
{
    if (a->type() != TypeArticle::Consommable || quantite <= 0 || quantite > a->stockTotal())
        return false;
    a->retirerDuStock(quantite);
return true;
}
std::vector<int> Planning::occupationDuMois(const Article* a, int premierJour, int nbJours) const
{
    std::vector<int> jours;
    for (int i = 0; i < nbJours; ++i)
        jours.push_back(occupation(a, premierJour + i));
    return jours;
}


ResultatRetour Planning::enregistrerRetour(int idReservation, int jourRetour, int casse, int penaliteParJour)
{
    ResultatRetour res = {false, 0, 0, 0, 0, 0};
    for (Reservation* r : m_reservations) {
        if (r->id == idReservation && !r->retournee) {
            r->retournee = true;
            res.trouve = true;
            res.joursRetard = jourRetour > r->fin ? jourRetour - r->fin : 0;
            res.retenueRetard = RetenueRetard(res.joursRetard, penaliteParJour);
            res.casse = casse > 0 ? casse : 0;
            res.retenueTotale = res.retenueRetard + res.casse;
            res.cautionRendue = CautionRendue(r->caution, res.retenueTotale);
            return res;
        }
    }
    return res;
}
std::vector<Manque> Planning::reserverCommande(const std::vector<Demande>& demandes, int debut, int fin)
{
    std::vector<Manque> manques;
    if (fin < debut) return manques;

    for (const Demande& d : demandes) {
        if (d.quantite <= 0) continue;
        int manquant = 0;
        if (d.article->type() == TypeArticle::Consommable) {
            int vendu = std::min(d.quantite, d.article->stockTotal());
            vendre(d.article, vendu);
            manquant = d.quantite - vendu;
        } else {
            manquant = reserver(d.article, d.quantite, debut, fin).manquant;
        }
        if (manquant > 0)
            manques.push_back({d.article->nom(), manquant});
    }
    return manques;
}

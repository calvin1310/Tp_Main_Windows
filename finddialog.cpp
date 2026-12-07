#include <QLabel>
#include <QLineEdit>
#include <QCheckBox>
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QRegularExpression>

#include "finddialog.h"

FindDialog::FindDialog(QWidget *parent) : QDialog(parent)
{
    label = new QLabel(tr("&Recherche :"));
    texteRecherche = new QLineEdit;
    label->setBuddy(texteRecherche);

    respecterCasse = new QCheckBox(tr("Respecter la &casse"));
    rechercheArriere = new QCheckBox(tr("Chercher en &arrière"));
    rechercheRegExp = new QCheckBox(tr("Utiliser des expressions &régulières"));

    boutonRechercher = new QPushButton(tr("&Rechercher"));
    boutonRechercher->setDefault(true);
    boutonRechercher->setEnabled(false);
    boutonFermer = new QPushButton(tr("&Fermer"));

    connect(texteRecherche, SIGNAL(textChanged(const QString &)),
            this, SLOT(validerBouton(const QString &)));
    connect(boutonRechercher, SIGNAL(clicked()), this, SLOT(clicRechercher()));
    connect(boutonFermer, SIGNAL(clicked()), this, SLOT(close()));

    QHBoxLayout *topLeftLayout = new QHBoxLayout;
    topLeftLayout->addWidget(label);
    topLeftLayout->addWidget(texteRecherche);

    QVBoxLayout *leftLayout = new QVBoxLayout;
    leftLayout->addLayout(topLeftLayout);
    leftLayout->addWidget(respecterCasse);
    leftLayout->addWidget(rechercheArriere);
    leftLayout->addWidget(rechercheRegExp);

    QVBoxLayout *rightLayout = new QVBoxLayout;
    rightLayout->addWidget(boutonRechercher);
    rightLayout->addWidget(boutonFermer);
    rightLayout->addStretch();

    QHBoxLayout *mainLayout = new QHBoxLayout;
    mainLayout->addLayout(leftLayout);
    mainLayout->addLayout(rightLayout);
    setLayout(mainLayout);

    setWindowTitle(tr("Rechercher..."));
    setFixedHeight(sizeHint().height());
}

void FindDialog::validerBouton(const QString &texte)
{
    boutonRechercher->setEnabled(!texte.isEmpty());
}

void FindDialog::clicRechercher()
{
    QString texte = texteRecherche->text();
    Qt::CaseSensitivity cs = respecterCasse->isChecked() ? Qt::CaseSensitive
                                                         : Qt::CaseInsensitive;

    if (rechercheRegExp->isChecked())
    {
        QRegularExpression re(texte,
                              cs == Qt::CaseSensitive
                                  ? QRegularExpression::NoPatternOption
                                  : QRegularExpression::CaseInsensitiveOption);
        if (rechercheArriere->isChecked())
            emit rechercherPrecedent(re, cs);
        else
            emit rechercherSuivant(re, cs);
    }
    else
    {
        if (rechercheArriere->isChecked())
            emit rechercherPrecedent(texte, cs);
        else
            emit rechercherSuivant(texte, cs);
    }
}
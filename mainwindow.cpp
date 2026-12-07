#include <QApplication>
#include <QMenu>
#include <QMenuBar>
#include <QAction>
#include <QTextEdit>
#include <QTextDocument>
#include <QTextCursor>
#include <QMessageBox>
#include <QFileDialog>
#include <QFile>
#include <QFont>
#include <QKeySequence>
#include <QRegularExpression>

#include "mainwindow.h"
#include "finddialog.h"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), findDialog(nullptr)
{
    setupEditor();
    setupFileMenu();
    setupEditMenu();
    setupHelpMenu();
    setupFind();
    setCentralWidget(editor);
    setWindowTitle(tr("Éditeur"));
}

void MainWindow::setupEditor()
{
    QFont font("Courier", 10);
    font.setFixedPitch(true);
    editor = new QTextEdit;
    editor->setFont(font);
}

void MainWindow::setupFileMenu()
{
    QMenu *fileMenu = new QMenu(tr("&Fichier"), this);
    menuBar()->addMenu(fileMenu);

    fileMenu->addAction(tr("&Nouveau"), QKeySequence::New, this, SLOT(nouveau()));
    fileMenu->addAction(tr("&Ouvrir..."), QKeySequence::Open, this, SLOT(ouvrir()));
    fileMenu->addAction(tr("&Quitter"), QKeySequence::Quit, qApp, SLOT(quit()));
}

void MainWindow::setupEditMenu()
{
    QMenu *editMenu = new QMenu(tr("É&dition"), this);
    menuBar()->addMenu(editMenu);

    QAction *actionRechercher = new QAction(tr("Rechercher"), this);
    actionRechercher->setShortcut(tr("Ctrl+F"));
    connect(actionRechercher, SIGNAL(triggered()), this, SLOT(rechercher()));
    editMenu->addAction(actionRechercher);
}

void MainWindow::setupHelpMenu()
{
    QMenu *helpMenu = new QMenu(tr("&Aide"), this);
    menuBar()->addMenu(helpMenu);
    helpMenu->addAction(tr("À &propos"), this, SLOT(aPropos()));
}

void MainWindow::setupFind()
{
    findDialog = new FindDialog(this);

    connect(findDialog, SIGNAL(rechercherSuivant(const QString &, Qt::CaseSensitivity)),
            this, SLOT(rechercherSuivant(const QString &, Qt::CaseSensitivity)));
    connect(findDialog, SIGNAL(rechercherPrecedent(const QString &, Qt::CaseSensitivity)),
            this, SLOT(rechercherPrecedent(const QString &, Qt::CaseSensitivity)));
    connect(findDialog, SIGNAL(rechercherSuivant(const QRegularExpression &, Qt::CaseSensitivity)),
            this, SLOT(rechercherSuivant(const QRegularExpression &, Qt::CaseSensitivity)));
    connect(findDialog, SIGNAL(rechercherPrecedent(const QRegularExpression &, Qt::CaseSensitivity)),
            this, SLOT(rechercherPrecedent(const QRegularExpression &, Qt::CaseSensitivity)));
}

void MainWindow::nouveau()
{
    editor->clear();
}

void MainWindow::ouvrir()
{
    QString nom = QFileDialog::getOpenFileName(this, tr("Ouvrir un fichier"),
                                               "", tr("Tous les fichiers (*)"));
    if (nom.isEmpty())
        return;
    QFile file(nom);
    if (file.open(QFile::ReadOnly | QFile::Text))
        editor->setPlainText(QString::fromUtf8(file.readAll()));
}

void MainWindow::aPropos()
{
    QMessageBox::about(this, tr("À propos"),
                       tr("<b>Éditeur</b> : TP n°3 Qt (QMainWindow)"));
}

void MainWindow::rechercher()
{
    findDialog->show();
    findDialog->raise();
    findDialog->activateWindow();
}

void MainWindow::finRecherche(bool arriere)
{
    QMessageBox::information(this, tr("Information"), tr("Recherche terminée !"));
    editor->moveCursor(arriere ? QTextCursor::End : QTextCursor::Start);
}

void MainWindow::rechercherSuivant(const QString &texte, Qt::CaseSensitivity cs)
{
    QTextDocument::FindFlags flags;
    if (cs == Qt::CaseSensitive)
        flags |= QTextDocument::FindCaseSensitively;

    QTextCursor found = editor->document()->find(texte, editor->textCursor(), flags);
    if (!found.isNull())
    {
        editor->setTextCursor(found);
        editor->ensureCursorVisible();
    }
    else
        finRecherche(false);
}

void MainWindow::rechercherPrecedent(const QString &texte, Qt::CaseSensitivity cs)
{
    QTextDocument::FindFlags flags = QTextDocument::FindBackward;
    if (cs == Qt::CaseSensitive)
        flags |= QTextDocument::FindCaseSensitively;

    QTextCursor found = editor->document()->find(texte, editor->textCursor(), flags);
    if (!found.isNull())
    {
        editor->setTextCursor(found);
        editor->ensureCursorVisible();
    }
    else
        finRecherche(true);
}

void MainWindow::rechercherSuivant(const QRegularExpression &re, Qt::CaseSensitivity cs)
{
    Q_UNUSED(cs);
    QTextCursor found = editor->document()->find(re, editor->textCursor());
    if (!found.isNull())
    {
        editor->setTextCursor(found);
        editor->ensureCursorVisible();
    }
    else
        finRecherche(false);
}

void MainWindow::rechercherPrecedent(const QRegularExpression &re, Qt::CaseSensitivity cs)
{
    Q_UNUSED(cs);
    QTextCursor found = editor->document()->find(re, editor->textCursor(),
                                                 QTextDocument::FindBackward);
    if (!found.isNull())
    {
        editor->setTextCursor(found);
        editor->ensureCursorVisible();
    }
    else
        finRecherche(true);
}
#include "searchbar.h"
#include "ui_searchbar.h"
#include "ui_results.h"

SearchBar::SearchBar(Controller& controller, FilterWidget& filters, Galaxy& g, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::SearchBar)
    , c(controller)
    , filters(filters)
    , g(g)
{
    ui->setupUi(this);
    //Add functionality with enter pressing
    connect(ui->lineEdit, &QLineEdit::returnPressed, this, &SearchBar::search);
}

SearchBar::~SearchBar()
{
    delete ui;
}

void SearchBar::search() {
    //Get text from textbox, const ensures 0 modification during search
    const QString search = ui->lineEdit->text();
    qDebug() << "Performing search";
    //Add filters to search
    qDebug() << "Adding filters";
    //Check filters widget if it has any active filters (min max not default value, statics not "skip")
    //Create filter vectors
    QVector<QString> type;
    QVector<QString> filterstrings;
    if(filters.isDiameterFiltered()) {
        qDebug() << "Adding diameter to filters";
        type.push_back(Stars::Col::Diameter);
        filterstrings.push_back(filters.getDiameterMin());
        filterstrings.push_back(filters.getDiameterMax());
    }
    if(filters.isMassFiltered()) {
        qDebug() << "Adding mass to filters";
        type.push_back(Stars::Col::Mass);
        filterstrings.push_back(filters.getMassMin());
        filterstrings.push_back(filters.getMassMax());
    }
    if(filters.isDistFiltered()) {
        qDebug() << "Adding distance to filters";
        type.push_back(Stars::Col::Distance);
        filterstrings.push_back(filters.getDistMin());
        filterstrings.push_back(filters.getDistMax());
    }
    if(filters.isRaFiltered()) {
        qDebug() << "Adding Ra to filters";
        type.push_back(Stars::Col::Ra);
        filterstrings.push_back(filters.getRaMin());
        filterstrings.push_back(filters.getRaMax());
    }
    if(filters.isDecFiltered()) {
        qDebug() << "Adding Dec to filters";
        type.push_back(Stars::Col::Dec);
        filterstrings.push_back(filters.getDecMin());
        filterstrings.push_back(filters.getDecMax());
    }
    if(filters.isLuminosityFiltered()) {
        qDebug() << "Adding luminosity to filters";
        type.push_back(Stars::Col::Luminosity);
        filterstrings.push_back(filters.getLuminosityMin());
        filterstrings.push_back(filters.getLuminosityMax());
    }
    if(filters.isSpectralClassFiltered()) {
        qDebug() << "Adding spectralclass to filter";
        type.push_back(Stars::Col::SpectralClass);
        filterstrings.push_back("static");
        if(filters.getSpectralClass() != "ANY") {
            filterstrings.push_back(filters.getSpectralClass());
        } else {
            //Empty string to get any type of spectral class
            filterstrings.push_back("");
        }
    }
    qDebug() << "Filters added";
    //Get entries from database of all stars that match and put them in a list for the user to view
    QList<Star*> stars = c.getStarManager()->search(search, type, filterstrings);
    qDebug() << "Search done";
    //Create the tableview via results ui
    Results* res = new Results(12, stars, g);
    res->setWindowTitle("Stars");
    res->resize(700, 500);
    res->setAttribute(Qt::WA_DeleteOnClose);
    res->loadPage();
    res->show();
    qDebug() << "Disaplying search";
}

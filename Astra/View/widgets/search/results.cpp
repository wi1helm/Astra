#include "results.h"
#include "ui_results.h"

Results::Results(int rows, const QList<Star*> data, Galaxy& g, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Results)
    , data(data)
    , g(g)
    , rowcount(rows)
{
    //Harcode 2 columns for now, which will be name and color
    int columns = 2;
    ui->setupUi(this);
    ui->tw_stars->setRowCount(rows);
    ui->tw_stars->setColumnCount(columns);
    ui->tw_stars->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    page = 0;
    max_page = data.size() / rows;
    if(data.size() == max_page*rows) {
        //Don't get another page since that page will be empty, bug when exactly row*k = data.size()
        max_page--;
    }
    ui->l_page->setText(QString("%1 / %2").arg(page).arg(max_page));
    //Debug for data going in
    for(long long int i = 0; i < data.size(); i++) {
        qDebug() << "Starname: " << data[i]->getName();
    }
    //Setup for pressing stars via rows
    ui->tw_stars->setEditTriggers(QAbstractItemView::NoEditTriggers);
    connect(ui->tw_stars, &QTableWidget::cellClicked, this, &Results::onCellClicked);
}

Results::~Results() {
    data.clear();
    ui->tw_stars->clear();
    delete ui;
}

void Results::loadPage() {
    ui->tw_stars->clear();
    //Make an iterator to follow for the items and append what we want
    auto it = data.constBegin();
    if(data.constBegin() == data.constEnd()) {
        //Search gave 0 results
        ui->le_infobox->setText("No Stars found with search");
        return;
    }
    //Set header fields
    ui->tw_stars->setHorizontalHeaderLabels(QStringList() << "Name" << "Colour");
    //Paging is checked by next and previous buttons to ensure that we do not increase iterator too much
    it += page*ui->tw_stars->rowCount();
    qDebug() << "Size of search: " << data.size();
    qDebug() << "Page calculation: " << page*ui->tw_stars->rowCount();
    //qDebug() << "Starname at iterator: " << (*it)->getName();
    for(int row = 0; row < ui->tw_stars->rowCount(); row++) {
        //Check so that we have not reach end on last page
        if(it == data.constEnd())
            break;
        Star* temp = *it;
        qDebug() << "Starname in loop: " << temp->getName();
        //Set each item, plus the column  data
        ui->tw_stars->setItem(row, 0, new QTableWidgetItem(temp->getName()));
        //set background to actual colour
        QTableWidgetItem* colouritem = new QTableWidgetItem();
        colouritem->setBackground(temp->getColor());
        ui->tw_stars->setItem(row, 1, colouritem);
        it++;
    }
    ui->le_infobox->setText("Page loaded");
}

void Results::on_b_next_clicked() {
    if(page == max_page)
        return;
    //Go to next page and load it
    page++;
    loadPage();
    ui->l_page->setText(QString("%1 / %2").arg(page).arg(max_page));
}

void Results::on_b_prev_clicked() {
    if(page == 0)
        return;
    //Go to previous page and load it
    page--;
    loadPage();
    ui->l_page->setText(QString("%1 / %2").arg(page).arg(max_page));
}

void Results::onCellClicked(int row, int column) {
    qDebug() << "Row clicked: " << row;
    qDebug() << "Column clicked: " << column;

    int index = page * rowcount + row;

    // return if index is out of range
    if (index < 0 || index >= data.size()) {
        return;
    }

    Star* move = data.at(index);

    qDebug() << "Star selected is: "
             << move->getName()
             << " With ID: "
             << move->getId();

    g.selectStar(move);
    g.orbitStar(move);

    ui->le_infobox->setText("Successfully moved to star");
}

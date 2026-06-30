#include "middle.h"

Middle::Middle(Controller &controller, Galaxy& galaxy, QWidget *parent)
    : QWidget{parent}
    , controller(controller)
    , galaxy(galaxy)
    , filterwidget(controller)
{
    this->layout = new QVBoxLayout(this);
    this->layout->setContentsMargins(0, 20, 0, 20);

    createSearch();
    // Detta gör att search landar i toppen och buttons i botten.
    this->layout->addStretch();
    createButtons();
}

void Middle::createSearch() {

    this->searchLayout = new QHBoxLayout();

    // Skapa en contriner som vi kan applicera stylesheets på för alla knappar skapa typ en toolbar.
    QWidget* container = new QWidget(this);
    container->setLayout(this->searchLayout);

    this->searchBar = new SearchBar(controller, filterwidget, galaxy, container);
    this->filterButton = new FilterButton(container);
    // Sätt i ordning dem ska finnas från vänster till höger
    this->searchLayout->addStretch();
    this->searchLayout->addWidget(searchBar);
    this->searchLayout->addWidget(filterButton);
    this->searchLayout->addStretch();

    this->layout->addWidget(container, 0, Qt::AlignCenter);

    //Connect the filterwidget to the galaxy so they can render filtered stars
    connect(&filterwidget, &FilterWidget::FilterToRender, &galaxy, &Galaxy::render);


    connect(filterButton,&QToolButton::clicked,this,[this](){
        //position the filterpopup under the button
        QPoint pos = filterButton->mapToGlobal(QPoint(0, filterButton->height()));
        emit filterButtonClicked(pos);
    });

    connect(this, &Middle::filterButtonClicked, &this->filterwidget,&FilterWidget::toggle);
}

void Middle::createButtons() {


    this->buttonsLayout = new QHBoxLayout();

    // Skapa en contriner som vi kan applicera stylesheets på för alla knappar skapa typ en toolbar.
    QWidget* container = new QWidget(this);
    container->setLayout(this->buttonsLayout);
    container->setStyleSheet(
        "border: 2px solid #353535;"
        "border-radius: 5px;"
        "padding: 3px;"
        );

    this->helpButton = new HelpButton(container);
    this->homeButton = new HomeButton(container);
    this->userButton = new UserButton(container);
    this->perspectiveButton = new PerspectiveButton(container);
    // Sätt i ordningen dem ska finnas från vänster till höger.
    this->buttonsLayout->addStretch();
    this->buttonsLayout->addWidget(helpButton);
    this->buttonsLayout->addWidget(homeButton);
    this->buttonsLayout->addWidget(perspectiveButton);
    this->buttonsLayout->addWidget(userButton);
    this->buttonsLayout->addStretch();

    this->layout->addWidget(container, 0, Qt::AlignCenter);

    connect(this->userButton, &QToolButton::clicked, this, &Middle::userButtonClicked);
    connect(this->helpButton, &QToolButton::clicked, this, &Middle::helpButtonClicked);

    connect(this->homeButton, &QToolButton::clicked, this, &Middle::homeButtonClicked);
    connect(this->perspectiveButton, &QToolButton::clicked, this, &Middle::perspectiveButtonClicked);


}




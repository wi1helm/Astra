#include "view.h"
#include <QLayout>
#include <QQuickItem>
#include <QQmlProperty>

View::View(Controller &controller)
    : QMainWindow()
{
    this->galaxy = new Galaxy(controller, this);
    setCentralWidget(galaxy);
    help = new HelpWidget();
    createOverlay(controller);
    help->hide();
    showFullScreen();
}

View::~View() {
    delete galaxy;
}

void View::createOverlay(Controller &controller) {


    QGridLayout *layout = new QGridLayout(galaxy);

    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    layout->setColumnStretch(0, 1);
    layout->setColumnStretch(1, 2);
    layout->setColumnStretch(2, 1);

    // loading ruta
    this->loadingWidget = new Loading(galaxy);
    layout->addWidget(this->loadingWidget, 0, 1, Qt::AlignCenter);

    this->star = new StarSidebar(controller, this->galaxy);
    this->star->hide();
    layout->addWidget(this->star, 0, 0, Qt::AlignLeft);

    this->middle = new Middle(controller, *(this->galaxy), this->galaxy);
    layout->addWidget(this->middle, 0, 1);

    this->user = new UserSidebar(controller, *(this->galaxy), this->galaxy);
    this->zoom = new ZoomSlider(this->galaxy);

    QHBoxLayout *rightLayout = new QHBoxLayout();
    rightLayout->setContentsMargins(0, 0, 0, 0);
    rightLayout->setSpacing(0);
    rightLayout->addStretch();
    rightLayout->addWidget(this->zoom);
    rightLayout->addWidget(this->user);

    layout->addLayout(rightLayout, 0, 2);

    qDebug() << this->zoom;
    qDebug() << this->loadingWidget;
    qDebug() << this->galaxy;

    connect(this->middle, &Middle::userButtonClicked, this->user, &UserSidebar::toggle);
    connect(this->middle, &Middle::helpButtonClicked, this->help, &HelpWidget::toggle);
    /**
     * @brief connects the output to favorite button to update the state when login out.
     * @author Wilhelm
     */
    connect(this->user->getUserWidget(), &UserWidget::loggedOut, this->star->getFavoriteButton(),&FavoriteButton::updateState);
    connect(this->user->getUserWidget(), &UserWidget::loggedIn, this->star->getFavoriteButton(),&FavoriteButton::updateState);
    /**
     * @author Felicia
     */
    connect(galaxy, SIGNAL(openInfo()), this->star, SLOT(openInfo()));

    /**
     * @author Wilhelm
     */
    connect(controller.getStarManager(), &StarManager::render, galaxy, [this, &controller]() {
        galaxy->render(controller.getStarManager()->getStars());
    });

    /**
     * @author Linus
     */
    connect(this->zoom, &ZoomSlider::zoomSliderSlid, galaxy, [this](int zoomValue) {
        // map 0–99 → 0–MAX_ZOOM_OFFSET
        double offset = (zoomValue / 99.0) * Stars::Orbit::MAX_ZOOM_OFFSET;
        this->galaxy->setZoom(offset);
    });
    connect(this->galaxy, SIGNAL(zoomUpdateSlider(int)), this->zoom, SLOT(onZoomUpdate(int)));



    /**
     * @author Linus & Wilhelm
     */
    connect(this->middle, &Middle::homeButtonClicked, galaxy, [this, &controller]() {
        Star* sun = controller.getStarManager()->getSun();
        if (sun) {
            galaxy->selectStar(sun);   // sätter selected + emit openInfo()
            galaxy->orbitStar(sun);    // flyger till solen
        } else {
            // fallback om stjärnor inte laddats än
            galaxy->orbitPoint(QVector3D(0, 0, 0));
        }
    });

    /**
     * @author Felicia & Wilhelm
     */
    connect(this->middle, &Middle::perspectiveButtonClicked, galaxy, [this]() {
        this->galaxy->setZoom(0, true);
    });
    /**
     * @author Wilhelm
     */
    connect(controller.getStarManager(), SIGNAL(setLoadingText(QString)), this->loadingWidget, SLOT(showText(QString)));
    connect(this->galaxy, SIGNAL(setLoadingText(QString)), this->loadingWidget, SLOT(showText(QString)));
    connect(this->galaxy, SIGNAL(doneRendering()), this->loadingWidget, SLOT(hideText()));
}

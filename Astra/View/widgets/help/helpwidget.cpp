#include "helpwidget.h"
#include "ui_helpwidget.h"

HelpWidget::HelpWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::HelpWidget)
{
    ui->setupUi(this);
    //connect(ui->b_ok, SIGNAL(clicked()), this, SLOT(on_b_ok_clicked()));
    //connect(ui->b_cancel, SIGNAL(clicked()), this, SLOT(on_b_skip_clicked()));

    //Initilize vector and iterator
    information = {QString("Welcome to Astra!\n"
                           "This tutorial will teach you how to navigate this beautiful star sky."),
                   QString("To navigate around a star, click the right mouse button and drag the mouse across the mousepad.\n"
                           "To zoom in or out, use the mouse buttons scroll wheel.\n"
                           "Alternatively, you can use the zoom slider on the %1 side of the screen").arg("right"),
                   QString("Great! Let's navigate to the stars now.\n"
                           "By pressing a star you will see information about it, and by double clicking, it'll take you to the star you pressed.\n"),
                   QString("You can favourite a star by pressing the star icon in the information window.\n"
                           "This will also allow you to come back to it later"),
                   QString("Let's navigate the buttons. In the middle on the bottom of your screen you have four buttons.\n"
                           "The first button, the %1 will bring up this help menu again.\n"
                           "The second button, the %2 will bring you back to the sun.\n"
                           "The third button, the %3 will set your position inside the selected star.\n"
                           "The fourth button, the %4 will open a user menu called the userpanel.\n").arg("questionmark", "house", "telescope", "person"),
                   QString("Within the userpanel you can login with a username and password if you have an account. Creating an account is free and encouraged.\n"
                           "To create an account, all you have to do is put in a desired username and password, and press the sign up button. This button will automatically log you in, as long as another user doesn't have the same username as you.\n"
                           "By creating an account, you will be able to favourite a star, and later go to your favorites to find it again. You do this by pressing the %1 symbol %2.\n"
                           "To log out, just press the logout button.").arg("star", "in the star info panel"),
                   QString("Now let's focus on filtering and searching.\n"
                           "The searchbar is at the top of the screen, and to the right of it a filter button that will open up a filter panel.\n"
                           "Searching for a star will apply the filters to your search, so remember to remove them when searching, and not wanting filters applied.\n"
                           "To search for a star, just press the search box, enter the name of the star, or part of the name, and navigate through the results menu.\n"
                           "Within the results menu you can press a row, and it'll take you to that star."),
                   QString("Applying filters is easy.\n"
                           "Within the filterbox there are mutliple fields, with a min and max text at the top.\n"
                           "Fill in these fields with numbers and they will be applied to your next search.\n"
                           "There is also a spectral class box that you can select a spectral class from, and leaving it empty will include every spectralclass.\n"
                           "To apply the filters to the stars on screen, just hit the button 'Apply filters' and the star sky will show only the stars within your desired parameters.\n"),
                   QString("Now you are ready to navigate the stars, have fun!")};
    iterator = information.cbegin();

    first_press = true;
    //this->setAttribute(Qt::WA_DeleteOnClose);

}

HelpWidget::~HelpWidget() {
    delete ui;
}

void HelpWidget::on_b_ok_clicked() {
    if(iterator == information.cbegin() && first_press) {
        //Update UI first and then iterator
        ui->te_info->setText(*iterator);
        first_press = false;
        ui->b_ok->setText("ok");
        ui->b_skip->setText("back");
        return;
    }
    //Update iterator then ui
    qDebug() << "iterator: " << std::distance(iterator, information.cend());
    ++iterator;
    if(iterator == information.cend()) {
        qDebug() << "Iterator is same as iterator end in help widget";
        this->close();
        return;
    }
    ui->te_info->setText(*iterator);
}

void HelpWidget::on_b_skip_clicked() {
    //close the window if the iterator is at the beginning
    //qDebug() << "Comparing iterator: " << iterator->toStdString() << "\nOriginal: " << information.cbegin()->toStdString();
    if(iterator == information.cbegin()) {
        this->close();
        return;
    }
    //Update the ui and reverse the iterator
    --iterator;
    ui->te_info->setText(*iterator);
}

void HelpWidget::toggle(){
    if(isVisible()){
        hide();
    }else {
        reset();
        show();
        }
};


void HelpWidget::reset(){
    iterator = information.cbegin();
    first_press = false;

    ui->te_info->setText(*iterator);
    ui->b_ok->setText("ok");
    ui->b_skip->setText("back");
}

#ifndef VIEW_H
#define VIEW_H

#include <QMainWindow>
#include <QHBoxLayout>
#include "galaxy.h"
#include "widgets/buttons/perspectivebutton.h"
#include "widgets/starsidebar.h"
#include "widgets/middle.h"
#include "widgets/usersidebar.h"
#include "widgets/zoomslider.h"
#include "widgets/help/helpwidget.h"
#include "controller.h"
#include "widgets/loading/loading.h"

class View : public QMainWindow
{
    Q_OBJECT
public:
    View(Controller &controller);
    ~View();

private:
    void createOverlay(Controller &controller);

    Galaxy       *galaxy;
    StarSidebar  *star;
    Middle       *middle;
    UserSidebar *user;
    ZoomSlider   *zoom;
    HelpWidget   *help;
    Loading      *loadingWidget;
};

#endif // VIEW_H

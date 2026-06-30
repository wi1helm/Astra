#ifndef HELPWIDGET_H
#define HELPWIDGET_H

#include <QtCore>
#include <QWidget>
#include <vector>

namespace Ui {
class HelpWidget;
}
//This widget is used to help users navigate the program
/**
 * @brief The HelpWidget class is a widget to explain the program
 * @author Andreas Claesson & Felicia Johansson
 */
class HelpWidget : public QWidget {
    Q_OBJECT
    friend class TestWidgetUI;
public:
    explicit HelpWidget(QWidget *parent = nullptr);
    ~HelpWidget();
public slots:
           void toggle();
private:
    Ui::HelpWidget *ui;
    std::vector<QString> information;
    std::vector<QString>::const_iterator iterator;
    bool first_press;
    void reset();
private slots:
    /**
     * @brief on_b_ok_clicked goes forward with informative text about the program via the private vector
     */
    void on_b_ok_clicked();
    /**
     * @brief on_b_skip_clicked Either closes down the help menu or goes backwards depending on where what the help menu is displaying in the moment
     */
    void on_b_skip_clicked();
};

#endif

//Original message in helpwidget box (html)
/*
 * <!DOCTYPE HTML PUBLIC "-//W3C//DTD HTML 4.0//EN" "http://www.w3.org/TR/REC-html40/strict.dtd">
<html><head><meta name="qrichtext" content="1" /><meta charset="utf-8" /><style type="text/css">
p, li { white-space: pre-wrap; }
hr { height: 1px; border-width: 0; }
li.unchecked::marker { content: "\2610"; }
li.checked::marker { content: "\2612"; }
</style></head><body style=" font-family:'Ubuntu Sans'; font-size:11pt; font-weight:400; font-style:normal;">
<p style=" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;">Hello there {<span style=" color:#ed333b;">g</span>en<span style=" font-weight:700; text-decoration: underline;">e</span><span style=" font-weight:700; text-decoration: underline; color:#26a269;">r</span><span style=" font-weight:700; text-decoration: underline;">a</span>l <span style=" font-weight:700; font-style:italic;">K</span>e<span style=" font-style:italic;">n</span><span style=" color:#813d9c;">ob</span>i}</p>
<p style=" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;">This tutorial will get you aquainted with the program and it's controls.</p>
<p style=" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;">To skip this tutorial, press <span style=" font-weight:700;">Skip</span>, otherwise, press <span style=" font-weight:700;">Start</span></p></body></html>
*/

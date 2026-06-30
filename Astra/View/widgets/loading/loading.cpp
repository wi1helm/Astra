#include "loading.h"
/**
* @author Wilhelm
*/
Loading::Loading(QWidget *parent)
    : QWidget{parent}
{
    // Layout
    QVBoxLayout *layout = new QVBoxLayout(this);

    messageLabel = new QLabel("", this);
    messageLabel->setAlignment(Qt::AlignCenter);

    layout->addWidget(messageLabel);
    setLayout(layout);

    // Gör så att bakgrunden ritas korrekt med stylesheet
    setAttribute(Qt::WA_StyledBackground, true);

    setStyleSheet(R"(
        Loading {
            background-color: #0d0d0f;
            border: 1px solid #2a2a2e;
            border-radius: 10px;
        }
        QLabel {
            color: #e0e0e0;
            font-size: 14px;
            font-weight: bold;
            font-family: 'Segoe UI', sans-serif;
        }
    )");

    // Fixera storleken så den ser ut som en snygg popup-ruta
    setFixedSize(300, 100);
    this->hide();
}
/**
* @author Wilhelm
*/
void Loading::showText(const QString &text) {
    messageLabel->setText(text);
    this->show();
}

/**
* @author Wilhelm
*/
void Loading::hideText() {
    this->hide();
}

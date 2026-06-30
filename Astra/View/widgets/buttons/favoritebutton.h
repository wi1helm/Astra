#ifndef FAVORITEBUTTON_H
#define FAVORITEBUTTON_H

#include <QToolButton>
#include <QWidget>
#include <QMessageBox>

#include "objects/star.h"
#include "controller.h"

/**
 * @brief FavoriteButton is a custom QToolButton used to
 *        favorite and unfavorite stars.
 *
 * The button automatically manages:
 * - Login validation
 * - Favorite state checking
 * - Icon updates
 * - Adding/removing favorites
 *
 * The button updates its state dynamically based on the
 * currently selected star and currently logged in account.
 *
 * @author Wilhelm Lidblad Jerrestål
 */
class FavoriteButton : public QToolButton
{
    Q_OBJECT

public:

    /**
     * @brief Constructs a FavoriteButton.
     *
     * Creates a favorite button with default styling,
     * icon behavior and click handling.
     *
     * @param controller Reference to the application controller
     * @param parent Parent widget
     * @param size Desired icon size
     *
     * @author Wilhelm Lidblad Jerrestål
     */
    explicit FavoriteButton(
        Controller& controller,
        QWidget *parent = nullptr,
        QSize size = QSize(32,32)
        );

    /**
     * @brief Sets the currently active star.
     *
     * Updates the internal star reference and refreshes
     * the favorite icon state.
     *
     * @param star Star to associate with the button
     *
     * @author Wilhelm Lidblad Jerrestål
     */
    void setStar(Star* star);

private slots:

    /**
     * @brief Handles button click events.
     *
     * Validates login state and toggles favorite status
     * for the currently selected star.
     *
     * @author Wilhelm Lidblad Jerrestål
     */
    void handleClick();

private:

    /**
     * @brief Checks whether the current star is favorited.
     *
     * @param account Account to check favorites for
     * @return true if the current star is favorited
     * @return false otherwise
     *
     * @author Wilhelm Lidblad Jerrestål
     */
    bool isFavorited(Account* account);

    /**
     * @brief Reference to the main application controller.
     */
    Controller& controller;

    /**
     * @brief Currently selected star associated with the button.
     */
    Star* currentStar = nullptr;
public slots:
    /**
     * @brief Updates the button icon state.
     *
     * Displays either the favorited or unfavorited icon
     * depending on current account favorite data.
     *
     * @author Wilhelm Lidblad Jerrestål
     */
    void updateState();

};

#endif // FAVORITEBUTTON_H

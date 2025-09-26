#ifndef _DECK_H_
#define _DECK_H_
#include "globals.h"

/// @brief Card suits
enum Suit
{
    SPADES = 0,
    HEARTS,
    DIAMONDS,
    CLUBS
};

/// @brief Card representation
struct Card
{
    Suit suit;  
    std::string value;

    /// @brief Get string representation of card
    /// @return string
    std::string ToString(); 

    /// @brief Card constructor
    /// @param suit_ 
    /// @param value_ 
    Card(Suit suit_, std::string value_);

    /// @brief Copy constructor
    /// @param other 
    Card(const Card& other);

    /// @brief Assingment overloading
    /// @param other 
    Card& operator=(const Card& other);
};

/// @brief Class for handling deck functionality such as shuffle
class Deck
{
public:
    Deck(uint16_t n_decks = 1 , const std::string& name_ = "Default Deck" );
    Deck(const Deck& other);
    ~Deck();
    Deck& operator=(const Deck& other);

    /// @brief Generates the deck
    void Regenerate(); 

    /// @brief Shuffles the deck and the cut the last 10% of the cards
    /// @param cut_pct percentage of cards to cut from the deck in float format
    void Shuffle_n_cut(float cut_pct = 0.1f);

    /// @brief Picks the card on top of the deck and moves it to discard pile. Warning: user must free card memory
    /// @return The next card or NULL if no card remaining
    Card* PickCard();

    /// @brief Number of cards left in current deck
    /// @return Number
    size_t CurrentCount();

    /// @brief Number of cards left in discard pile
    /// @return Number
    size_t DiscardCount();

    /// @brief Converts the deck into a string
    /// @return string
    std::string ToString();

    /// @brief Get the integer value of a card string
    /// @param string
    /// @return uint8 value
    static uint8_t GetCardValue(const std::string&);

    /// @brief Get string from suit enum
    /// @param suit 
    /// @return string
    static std::string GetSuitString(Suit suit);

private:
    std::vector<Card*> discard_pile;
    std::vector<Card*> current_deck;

    uint16_t n_deck; // Number of decks used
    std::string name; // Name of deck
};




#endif // _DECK_H_
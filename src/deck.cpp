#include "deck.h"

Card base_deck[]= 
{
    {Suit::CLUBS, "A"},
    {Suit::CLUBS, "2"},
    {Suit::CLUBS, "3"},
    {Suit::CLUBS, "4"},
    {Suit::CLUBS, "5"},
    {Suit::CLUBS, "6"},
    {Suit::CLUBS, "7"},
    {Suit::CLUBS, "8"},
    {Suit::CLUBS, "9"},
    {Suit::CLUBS, "10"},
    {Suit::CLUBS, "J"},
    {Suit::CLUBS, "D"},
    {Suit::HEARTS, "2"},
    {Suit::HEARTS, "3"},
    {Suit::HEARTS, "4"},
    {Suit::HEARTS, "5"},
    {Suit::HEARTS, "6"},
    {Suit::HEARTS, "7"},
    {Suit::HEARTS, "8"},
    {Suit::HEARTS, "9"},
    {Suit::HEARTS, "10"},
    {Suit::HEARTS, "J"},
    {Suit::HEARTS, "D"},
    {Suit::HEARTS, "A"},
    {Suit::SPADES, "A"}, 
    {Suit::SPADES, "2"},
    {Suit::SPADES, "3"},
    {Suit::SPADES, "4"},
    {Suit::SPADES, "5"},
    {Suit::SPADES, "6"},
    {Suit::SPADES, "7"},
    {Suit::SPADES, "8"},
    {Suit::SPADES, "9"},
    {Suit::SPADES, "10"},
    {Suit::SPADES, "J"},
    {Suit::SPADES, "D"},
    {Suit::DIAMONDS, "A"},
    {Suit::DIAMONDS, "2"},
    {Suit::DIAMONDS, "3"},
    {Suit::DIAMONDS, "4"},
    {Suit::DIAMONDS, "5"},
    {Suit::DIAMONDS, "6"},
    {Suit::DIAMONDS, "7"},
    {Suit::DIAMONDS, "8"},
    {Suit::DIAMONDS, "9"},
    {Suit::DIAMONDS, "10"},
    {Suit::DIAMONDS, "J"},
    {Suit::DIAMONDS, "D"}   
};

uint16_t base_deck_size = sizeof(base_deck)/sizeof(Card);

std::string suit_strings[]=
{
    "Spades",
    "Heart",
    "Diamond",
    "Club"
};

std::map<std::string, uint8_t> card_value =
{    
    {"2",2},
    {"3",3},
    {"4",4},
    {"5",5},
    {"6",6},
    {"7",7},
    {"8",8},
    {"9",9},
    {"10",10},
    {"J",10},
    {"D",10},
    {"K",10},
};

Card::Card(Suit suit_, std::string value_)
{
    suit = suit_;
    value = value_;
}

Card::Card(const Card& other)
{
    suit = other.suit;
    value = other.value;
}

std::string Card::ToString()
{
    std::stringstream ss;
    ss << suit_strings[suit] << ": " << value;
    return ss.str();
}

Card& Card::operator=(const Card& other)
{
    suit = other.suit;
    value = other.value;
    return *this;
}

Deck::Deck(uint16_t n_decks_  , const std::string& name_  )
{
    name = name_;
    n_deck = n_decks_;

    
    Regenerate();
}

Deck::Deck(const Deck& other)
{
    this->current_deck = other.current_deck;
    this->discard_pile = other.discard_pile;
    this->n_deck = other.n_deck;
    this->name = other.name;
}

Deck& Deck::operator=(const Deck& other)
{
    this->current_deck = other.current_deck;
    this->discard_pile = other.discard_pile;
    this->n_deck = other.n_deck;
    this->name = other.name;
    return *this;
}

Deck::~Deck()
{
    std::vector<Card*> discard_pile;
    for(auto card : discard_pile)
    {
        SAFE_DELETE(card);
    }
    discard_pile.clear();
    std::vector<Card*> current_deck;
    for(auto card : current_deck)
    {
        SAFE_DELETE(card);
    }
    current_deck.clear();
}


uint8_t Deck::GetCardValue(const std::string& key)
{
    return card_value[key];
}

std::string Deck::GetSuitString(Suit suit)
{
    return suit_strings[suit];
}

void Deck::Regenerate()
{
    
    for(auto card : current_deck)
    {
        delete card;
    }
    current_deck.clear();
    for(auto card: discard_pile)
    {
        delete card;
    }
    discard_pile.clear();
    
    // Fill deck
    for(uint16_t i=0; i < n_deck; i++)
    {
        for(auto bd_card : base_deck)
        {
            Card* card = new Card(bd_card);
            current_deck.push_back(card);
        }
    }
}


void Deck::Shuffle_n_cut(float cut_pct)
{
    // Shuffle
    std::random_device rd;
    std::default_random_engine rng{rd()}; 
    std::ranges::shuffle(current_deck, rng);

    // Cut
    size_t total_cards = current_deck.size() + discard_pile.size();
    int cut_cards =  (int)( cut_pct* total_cards);
    std::move(current_deck.end() - cut_cards, current_deck.end() ,std::back_inserter(discard_pile));

}

Card* Deck::PickCard()
{
    Card* card = nullptr;
    if(current_deck.size() > 0)
    {
        
        std::move(current_deck.begin(), current_deck.begin()+1 ,std::back_inserter(discard_pile));
        current_deck.erase(current_deck.begin(),current_deck.begin()+1);
        card = discard_pile.back();
    }
    return card;
}

size_t Deck::CurrentCount()
{
    return current_deck.size();
}

size_t Deck::DiscardCount()
{
    return discard_pile.size();
}

std::string Deck::ToString()
{
    std::stringstream ss;
    ss << name << std::endl;
    ss << "Total cards: " << (current_deck.size() + discard_pile.size()) << std::endl;
    ss << "Current Deck:" << std::endl;
    for(auto card : current_deck)
    {
        ss << " " <<card->ToString() << std::endl;
    }
    ss << "Discard Pile:" << std::endl;
    for(auto card : discard_pile)
    {
        ss << " " <<card->ToString() << std::endl;
    }
    return ss.str();
}

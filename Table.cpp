#include "Table.h"

class Table{
    private:
        //int firstPlayer_;       
        std::vector<std::unique_ptr<Card>> river;
        std::vector<std::unique_ptr<Player>> order;
        
        std::vector<int> currentBetInPot_; //tracks how much the player has bet each betting round.
        int currentPlayer_ = 0;
       
        int currentMinBet_;
        std::vector<std::unique_ptr<Player>> tiedPlayers;

        Pot* pot_ = nullptr;
        StartMenu* menu_ = nullptr;
        Deck* deck_ = nullptr;
        Player* player_ = nullptr;
        Player* botplayer_ = nullptr;

        //friend func var
        int actype;
    public:

        Table(Pot& pot, StartMenu& menu, Deck& deck, Player& player, Player& botplayer)
        : pot_(&pot), menu_(&menu), deck_(&deck), player_(&player), botplayer_(&botplayer){};

        int clampCurrPlayer_(int currentPlayer){//supposed to take in currentPlayer_
            if(currentPlayer > 3){
                currentPlayer_ = 0;
            }
        }

        void runStartMenu(){//runs the startmenu class
            menu_->play();
        }



        void assignPosition(Player player_){
            std::unique_ptr<Player> q = std::make_unique<Player> (player_);
            order.push_back(q);
            currentPlayer_++;
        }

        void removePosition(){ //when player folds
            //add move operation
            order.erase(order.begin() + currentPlayer_);
        }

        int getCurr(int currentPlayer){
            return currentPlayer_;
        }
        //void setCurr(int currentPlayer){
        //    currentPlayer_ = currentPlayer  idk if any other class will change currentPlayer
        //}

        void initialAnteTurn(int ante){//i'm not sure
            for(int i; i < 4; i++){
                order[i]->payAnte(ante);
            }
            
        }
        
        void orderTurn(std::vector<std::unique_ptr<Player>> table){//will use takeTurn. This is the betting round.
            int allCheck = 0;
            int allCall = 0;
            while(allCheck < table.size() && allCall < table.size() && table.size() > 1){//will run until every player has called, checked, or there is one player left
                takeTurn();
                //i need a way to check what action the player has taken.
            }    
        }
        void takeTurn(){//this will be tough. Last one to be built //std::unique_ptr<Player> player maybe it needs this parameter
            order[currentPlayer_]->chooseAction();//how do i put a struct in here. //this should probably take care of pot and balance manipulation
            currentPlayer_++;
            clampCurrPlayer_(currentPlayer_);
        }

        //std::unique_ptr<Card> drawCard(){//player has gethand function
            
        //}
        void dealCardToPlayer(std::unique_ptr<Player> player){//player has gethand function
            order[currentPlayer_]->getHand();
        }

        void showPlayerHand(std::unique_ptr<Player> player) const{//display class, not sure how to use it quite yet
            
        }

        void hidePlayerHand(std::unique_ptr<Player> player) const{//is this necessary?

        }

        int getMinBet() const{//when player calls 
            return currentMinBet_;
        }
        void setMinBet(int raise){//for when player raises
            currentMinBet_ = raise;
        }

        void subtractFromPlayer(std::unique_ptr<Player> player, int chips){//i cant modify player balance
            
        }
        //void addToPot(std::unique_ptr<Player> Player){function in pot class

        //}

        void compareScore(std::vector<std::unique_ptr<Card>> Hand) const{

        }

        void winner(std::vector<std::unique_ptr<Player>> Table){

        }

//friend funcs
    friend int action(Table table){
        table.actype = 0;
        while(table.actype <= 0 || table.actype > 4){
            std::cout << "Actions: (1)Fold, (2)Call, (3)Raise, (4)Check\n";
            std::cin >> table.actype;
            if(table.actype <= 0 || table.actype > 4){
                std::cout << "Use a number 1 through 4\n";
            }
        }
    }

    friend bool fold(Table table){//since this is a friend now, change func to handle moving removed player outOfScope in here
        int choice = 0;
        while(choice < 1 || choice > 2){
            std::cout << "Are you sure?: (1)Yes, (2)No\n";
            std::cin >> choice;
            if(choice < 1 || choice > 2){
                std::cout << "Use numbers 1 or 2\n";
            }
        }
        if(choice == 1){
            return true;//after true, remove this player from game order
        }
        else{
            return false;//after false, call action again
        }

    }

    friend void call(Table table){
        int currentBet = table.currentMinBet_ - table.currentBetInPot_[table.currentPlayer_];//tentative
        table.currentBetInPot_[table.currentPlayer_] += currentBet;
        //pot_->addToPot(currentBet);  //adds currBet to pot, doesn't work
        //remove currBet from playerBalance //i cant modify player balance
        
    }

    friend void raise(){//raise the bet 
        //i cant modify player balance
    }

    friend void check(){//if bet hasn't been raised, player adds 0 to pot and if whole table checks, river gets updated
        
    }
};
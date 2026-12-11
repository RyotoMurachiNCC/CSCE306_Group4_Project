#include "Table.h"

class Table{
    private:
        int firstPlayer_ = 0;        
        std::vector<std::unique_ptr<Card>> river;
        std::vector<std::unique_ptr<Player>> order;
        int currentPlayer_ = 0;
        int currentAnte_;
        std::vector<std::unique_ptr<Player>> tie;
    public:


        void assignPosition(Player Player_){
            std::unique_ptr<Player> q = std::make_unique<Player> (Player_);
            order.push_back(q);
            currentPlayer_++;
        }

        void removePosition(){ //when player folds
            order.erase(order.begin() + currentPlayer_);
        }

        int getCurr(int currentPlayer){
            return currentPlayer_;
        }
        //void setCurr(int currentPlayer){
        //    currentPlayer_ = currentPlayer  idk if any other class will change currentPlayer
        //}

        void takeTurn(std::unique_ptr<Player> Player){//this will be tough

        }

        std::unique_ptr<Card> drawCard(){

        }
        void dealCardToPlayer(std::unique_ptr<Player> Player){

        }

        void showPlayerHand(std::unique_ptr<Player> Player) const{

        }

        void hidePlayerHand(std::unique_ptr<Player> Player) const{

        }

        int getAnte() const{//when player calls 
            return currentAnte_;
        }
        void setAnte(int Ante){//for when player raises
            currentAnte_ = Ante;
        }

        void subtractFromPlayer(std::unique_ptr<Player> Player){

        }
        void addToPot(std::unique_ptr<Player> Player){

        }

        void compareScore(std::vector<std::unique_ptr<Card>> Hand) const{

        }

        void winner(std::vector<std::unique_ptr<Player>> Table){

        }

};  
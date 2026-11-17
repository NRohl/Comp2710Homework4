#include <iostream>
#include "bowling_frame.h"
#include <random>
#include <cstdlib>

using namespace std;

std::random_device dev_main;
std::mt19937 rng_main(dev_main());

int current_game_total(Bowling_Frame * first_frame)
{
	Bowling_Frame * temp = first_frame;
	int game_total = 0;
	int temp_total = 0;
	while(temp)
	{
		game_total += temp->frame_score();
		temp = temp->next_frame();
	}
	return game_total;	
}

int main(int argc, char *argv[])
{
	if(argc != 2)
	{
		//He's looking for this
		cout << "Error incorrect amount of arguments provided" << endl;
		return 0;
	}

	int num_players = atoi(argv[1]);

	if(num_players < 1)
	{
		cout << "Error incorrect number of players" << endl;
		return 0;
	}

	//Make frames
	Bowling_Frame ** players = new Bowling_Frame*[num_players];

	for(int i = 0; i < num_players; i++)
	{
		Bowling_Frame * f1 = NULL;
		Bowling_Frame * previous = NULL;

		for(int j = 1; j <= 10; j++)
		{
			Bowling_Frame * current = new Bowling_Frame(j);

			if(f1 == NULL)
			{
				f1 = current;
			}

			//link frames
			if(previous != NULL)
			{
				previous->next_frame(current);
				current->prev_frame(previous);
			}

			previous = current;
		}

		players[i] = f1;
	}

	//Frame scores	
	// Update scores by calling the first frame everytime. Otherwise scoring may not work correctly. 
	// REPLACE with For loop as no need for traversing
	for(int i = 0; i < num_players; i++)
	{
		for(int j = 0; j < 10; j++ ){
			players[i]->update_scores();
			players[i]->update_scores();
		}
	}

	//Print values
	for(int i = 0; i < num_players; i++)
	{
		//Iterate through list and print values
		Bowling_Frame * traverse = players[i];
	
		while(traverse)
		{
			cout << "Frame " << traverse->frame_num() << ": " << endl
			 	 << " Score 1: " << traverse->score1() << endl
			 	 << " Score 2: " << traverse->score2() << endl;

			traverse = traverse->next_frame();
		}

		cout << "\nTotal Game Score for Player "  << i + 1 << ": "
			 << current_game_total(players[i]) << "\n" << endl;
	}

	//Delete frames
	for(int i = 0; i < num_players; i++)
	{
		Bowling_Frame * traverse = players[i];

		while(traverse != NULL)
		{
			Bowling_Frame * next = traverse->next_frame();
			traverse->next_frame(NULL);
			traverse->prev_frame(NULL);
			delete traverse;
			traverse = next;
		}
	}

	delete [] players;

	return 0;
}

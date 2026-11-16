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
	/* this is crap but ill keep it just in case i want to do something with it idk
	// Add logic to get num players and create game for num players
	//make frames
	Bowling_Frame * f1 = new Bowling_Frame(1);
	Bowling_Frame * f2 = new Bowling_Frame(2);
	Bowling_Frame * f3 = new Bowling_Frame(3);

	//link frames together
	f1->next_frame(f2);

	f2->next_frame(f3);
	f2->prev_frame(f1);

	f3->prev_frame(f2);	

	//set frame scores	
	// Roll 1&2
	f1->update_scores();
	f1->update_scores();
	cout << "Frame 1 Total: " << current_game_total(f1) << endl;
	// Roll 3&4
	f1->update_scores();
	f1->update_scores();
	cout << "Frame 1 and 2 Total: " << current_game_total(f1) << endl;

	// Rolls 5&6
	f1->update_scores();
	f1->update_scores();
	cout << "Frame 1,2,and 3 Total: " << current_game_total(f1) << endl;

	//print values
	cout << "Frame " << f1->frame_num() << ": " << endl
		 << " Score 1: " << f1->score1() << endl
		 << " Score 2: " << f1->score2() << endl;

	cout << "Frame " << f2->frame_num() << ": " << endl
	     << " Score 1: " << f2->score1() << endl
		 << " Score 2: " << f2->score2() << endl;

	cout << "Frame " << f3->frame_num() << ": " << endl
	     << " Score 1: " << f3->score1() << endl
		 << " Score 2: " << f3->score2() << endl;

	//iterate through linked list and print values
	Bowling_Frame * traverse = f1;
	
	while(traverse)
	{
		cout << "Frame " << traverse->frame_num() << ": " << endl
		 	 << " Score 1: " << traverse->score1() << endl
		 	 << " Score 2: " << traverse->score2() << endl;

		traverse = traverse->next_frame();
	}
	*/

	if(argc != 2)
	{
		//He's looking for this
		cout << "Error incorrect amount of arguments provided" << endl;
		return 0;
	}

	int num_players = atoi(argv[1]);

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
		Bowling_Frame * traverse = players[i];

		while(traverse)
		{
			//Rolling
			traverse->update_scores();
			traverse->update_scores();

			traverse = traverse->next_frame();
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

#include "bowling_frame.h"
#include <random>
#include <iostream>

std::random_device dev;
std::mt19937 rng(dev());

Bowling_Frame::Bowling_Frame(int fnum)
{
	score1_ = 0;
	score2_ = 0;
	strike_ = false;
	spare_ = false;
	frame_num_ = fnum;
	frame_score_ = 0;

	next_frame_ = NULL;
	prev_frame_ = NULL;

	bonus_ = false;
	bonus1_ = 0;
	bonus2_ = 0;

	score_calculated_ = false;
	strike_calculated_ = false;
	spare_calculated_ = false;
}

Bowling_Frame::~Bowling_Frame()
{
	free(next_frame_);
	free(prev_frame_);
}

Bowling_Frame* Bowling_Frame::next_frame() { return next_frame_; }
void Bowling_Frame::next_frame( Bowling_Frame * new_frame ) { next_frame_ = new_frame; }

Bowling_Frame* Bowling_Frame::prev_frame() { return prev_frame_; }
void Bowling_Frame::prev_frame( Bowling_Frame * new_frame ) { prev_frame_ = new_frame; }

int Bowling_Frame::score1()				{ return score1_; }
void Bowling_Frame::score1( int score )	{ score1_ = score; }

int Bowling_Frame::score2()				{ return score2_; }
void Bowling_Frame::score2( int score )	{ score2_ = score; }

bool Bowling_Frame::strike() 			{ return strike_; }
void Bowling_Frame::strike(bool value )	{ strike_ = value; }

bool Bowling_Frame::spare() 			{ return spare_; }
void Bowling_Frame::spare(bool value )	{ spare_ = value; }
bool Bowling_Frame::spare_calculated()  { return spare_calculated_; }
bool Bowling_Frame::strike_calculated() { return strike_calculated_; }
bool Bowling_Frame::score_calculated() 	{ return score_calculated_; }
bool Bowling_Frame::bonus()             { return bonus_; }
int Bowling_Frame::bonus1()				{ return bonus1_; }
int Bowling_Frame::bonus2()				{ return bonus2_; }


int Bowling_Frame::frame_num()
{
	return frame_num_;
}

int Bowling_Frame::frame_score()
{
	return frame_score_; 
}

void Bowling_Frame::update_scores()
{
	std::cout << frame_num_ << " " << score1_ << " " << score2_ << " " << bonus1_ << " " << bonus2_ << std::endl;
	std::uniform_int_distribution<std::mt19937::result_type> dist10(0, 10);
	// Roll one logic
	if (!roll_one_)
	{
		score1_ = dist10(rng);
		roll_one_ = true;

		if(score1_ == 10) strike_ = true; 
	}
	// Roll two logic
	else if ( !strike_ && !roll_two_ ) 	
	{
		std::uniform_int_distribution<std::mt19937::result_type> distX(0,10 - score1_);
		score2_ = distX(rng); 
		roll_two_ = true;

		if ((score1_ + score2_) == 10) spare_ = true;
	}
	else if (next_frame_) 	
	{
		next_frame_->update_scores();
	}
	// STRIKE LOGIC
	if (!score_calculated_ && roll_two_ || !score_calculated_ && strike_ && !strike_calculated_){
		frame_score_ = score1_ + score2_;
		score_calculated_ = true;
	}
	if (strike() && !strike_calculated_ && score_calculated_){
		if(next_frame_){
			if (!next_frame_->score_calculated()){
				return;
			}
			if(next_frame_->strike()){
				frame_score_ += 10;
				if (next_frame_->next_frame() != NULL) {
					frame_score_ += next_frame_->next_frame()->score1();
				}
				else {
					frame_score_ += next_frame_->bonus1();
				}
			}
			else {
				frame_score_ += next_frame_->score1() + next_frame_->score2();
			}
		}
		// Award bonus rolls
		else {
			bonus_ = true;
			std::uniform_int_distribution<std::mt19937::result_type> dist10(0, 10);
			bonus1_ = dist10(rng);
			// if bonus is strike
			if (bonus1_ == 10){
				bonus2_ = dist10(rng);
			}
			else {
				std::uniform_int_distribution<std::mt19937::result_type> distX(0,10 - bonus1_);
				bonus2_ = distX(rng);
			}
			frame_score_ += bonus1_ + bonus2_;
		}
		// Keep from re-executing
		strike_calculated_ = true;
	}
	// SPARE LOGIC
	else if (spare() && !spare_calculated_ && score_calculated_){
		if (next_frame_) {
			if (!next_frame_->score_calculated()){
				return;
			}
			else {
				frame_score_ += next_frame_->score1();
			}
		}
		// Award bonus roll
		else {
			bonus_ = true;
			std::uniform_int_distribution<std::mt19937::result_type> dist10(0, 10);
			bonus1_ = dist10(rng);
			frame_score_ += bonus1_;
		}
		// Keep from re-executing
		spare_calculated_ = true;
	}
	std::cout << frame_num_ << " " << score1_ << " " << score2_ << " " << bonus1_ << " " << bonus2_ << std::endl;
	return;
}



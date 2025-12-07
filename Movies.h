#pragma once
#include <iostream>

using namespace std;

class Movie {
public:
	string color;
	string director_name;
	string num_critic_for_reviews;
	string duration;
	string director_facebook_likes;
	string actor_3_facebook_likes;
	string actor_2_name;
	string actor_1_facebook_likes;
	string gross;
	string genres;
	string actor_1_name;
	string movie_title;
	string num_voted_users;
	string cast_total_facebook_likes;
	string actor_3_name;
	string facenumber_in_poster;
	string plot_keywords;
	string movie_imdb_link;
	string num_user_for_reviews;
	string language;
	string country;
	string content_rating;
	string budget;
	string title_year;
	string actor_2_facebook_likes;
	string imdb_score;
	string aspect_ratio;
	string movie_facebook_likes;
	int id;


};
inline ostream& operator<<(ostream& out, const Movie& m) {
	out << m.movie_title;
	return out;
}

inline void display_movie(const Movie& m) {
	cout << "Title: " << m.movie_title << endl;
	cout << "Director: " << m.director_name << endl;
	cout << "Genres: " << m.genres << endl;
	cout << "IMDB Score: " << m.imdb_score << endl;
	cout << "Year: " << m.title_year << endl;
	cout << "Country: " << m.country << endl;
	cout << "Language: " << m.language << endl;
	cout << "Gross: " << m.gross << endl;
	cout << "Budget: " << m.budget << endl;
	cout << "Actor 1: " << m.actor_1_name << endl;
	cout << "Actor 2: " << m.actor_2_name << endl;
	cout << "Actor 3: " << m.actor_3_name << endl;
	cout << "Plot keywords: " << m.plot_keywords << endl;
	cout << "-----------------------------" << endl;
}
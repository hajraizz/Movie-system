#pragma once
#include "Movies.h"
#include <iostream>
#include<fstream>
#include<string>
#include<sstream>

//to remove dupes
bool movieExists(Movie* movies, int count, const string& title) {
	for (int i = 0; i < count; i++) {
		if (movies[i].movie_title == title) {
			return true;
		}
	}
	return false;
}
// r is no. of rows
Movie* read_data(string filename, int r, int& loadedCount) {
	fstream content;
	string header;

	content.open(filename, ios::in);
	if (!content.is_open()) {
		cout << "Error opening the file!" << endl;
		return nullptr;
	}
	getline(content, header); //To get the header row

	Movie* movies = new Movie[r];

	string line;
	int i = 0;

	while (getline(content, line) && i < r) {
		string totF[28];
		string x = ""; //x is the value to be asdded in any column
		int col = 0;
		bool check = true;
		for (int j = 0; j <= line.length(); j++) {
			char c;
			//Checking end of the line k if it is a comma or some real end
			if (j == line.length()) {
				c = ',';
			}
			else {
				c = line[j];
			}
			if (c == '"') {
				check = !check;
				continue;
			}
			if (c == ',' && check) {
				int st = 0;
				int end = x.length() - 1;
				/*while (st <= end && (x[st] == ' ' || x[st] == '\t' || x[st] == 0xA0 || x[st] == 0xC2)) st++;
				while (end >= st && (x[end] == ' ' || x[end] == '\t' || x[end] == 0xA0 || x[end] == 0xC2)) end--;*/

				while (st <= end) {
					if (x[st] == ' ' || x[st] == '\t') st++;
					else if (st < end && (unsigned char)x[st] == 0xC2 && (unsigned char)x[st + 1] == 0xA0) {
						st += 2;  //to remove the 2 special chars ?� from the title name
					}
					else break;
				}

				while (end >= st) {
					if (x[end] == ' ' || x[end] == '\t') end--;
					else if (end > st && (unsigned char)x[end] == 0xA0 && (unsigned char)x[end - 1] == 0xC2) {
						end -= 2;  //to remove the 2 special chars ?� from the title name
					}
					else break;
				}

				if (st <= end) {
					totF[col] = x.substr(st, end - st + 1);
				}
				else {
					totF[col] = "";
				}

				col++;
				x = "";
			}
			else {
				x += c;
			}
		}
		string newTitle = totF[11];
		if (!movieExists(movies, i, newTitle)) {
			movies[i].movie_title = newTitle;
			movies[i].color = totF[0];
			movies[i].director_name = totF[1];
			movies[i].num_critic_for_reviews = totF[2];
			movies[i].duration = totF[3];
			movies[i].director_facebook_likes = totF[4];
			movies[i].actor_3_facebook_likes = totF[5];
			movies[i].actor_2_name = totF[6];
			movies[i].actor_1_facebook_likes = totF[7];
			movies[i].gross = totF[8];
			movies[i].genres = totF[9];
			movies[i].actor_1_name = totF[10];
			movies[i].movie_title = totF[11];
			movies[i].num_voted_users = totF[12];
			movies[i].cast_total_facebook_likes = totF[13];
			movies[i].actor_3_name = totF[14];
			movies[i].facenumber_in_poster = totF[15];
			movies[i].plot_keywords = totF[16];
			movies[i].movie_imdb_link = totF[17];
			movies[i].num_user_for_reviews = totF[18];
			movies[i].language = totF[19];
			movies[i].country = totF[20];
			movies[i].content_rating = totF[21];
			movies[i].budget = totF[22];
			movies[i].title_year = totF[23];
			movies[i].actor_2_facebook_likes = totF[24];
			movies[i].imdb_score = totF[25];
			movies[i].aspect_ratio = totF[26];
			movies[i].movie_facebook_likes = totF[27];
			movies[i].id = i + 1;
			i++;
		}
		

	}

	content.close();

	cout << "Successfully loaded " << i << " movies." << endl;
	loadedCount = i;
	return movies;

}
// SQLiteTest2.h : Include file for standard system include files,
// or project specific include files.

#pragma once

#include <iostream>
#include <string>
#include <filesystem>
#include <unordered_set>

#include <sqlite_orm/sqlite_orm.h>
#include <taglib/tag.h>
#include <taglib/taglib.h>
#include <taglib/fileref.h>
#include <taglib/tpropertymap.h>
#include <taglib/tstringlist.h>

namespace fs = std::filesystem;

struct album {
	int id;
	std::wstring title;
	std::wstring album_artist;
	int release_year;
	std::string release_date;
};

struct track {
	int id;
	int album_id;
	std::wstring title;
	std::wstring artist;

	int original_year;
	std::string original_date;

	int track_number;
	int track_total;
	int disc_number;
	int disc_total;

	std::wstring publisher;
	std::string genre;
	std::string grouping;

	std::wstring location;
};

bool compare (album a, album b) {
	return (a.title == b.title) || (a.album_artist == b.album_artist) || (a.release_year == b.release_year);
}

using namespace sqlite_orm;

auto storage = make_storage("db.db", 
	make_table("albums",
		make_column("id", &album::id, primary_key().autoincrement()),
		make_column("title", &album::title),
		make_column("album_artist", &album::album_artist),
		make_column("release_year", &album::release_year),
		make_column("release_date", &album::release_date)
	),
	make_table("tracks",
		make_column("id", &track::id, primary_key().autoincrement()),
		make_column("album_id", &track::album_id),
		make_column("title", &track::title),
		make_column("artist", &track::artist),
		make_column("original_year", &track::original_year),
		make_column("original_date", &track::original_date),
		make_column("track_number", &track::track_number),
		make_column("track_total", &track::track_total),
		make_column("disc_number", &track::disc_number),
		make_column("disc_total", &track::disc_total),
		make_column("publisher", &track::publisher),
		make_column("genre", &track::genre),
		make_column("grouping", &track::grouping),
		make_column("location", &track::location)
	)
);

// TODO: Reference additional headers your program requires here.

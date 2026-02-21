// SQLiteTest2.cpp : Defines the entry point for the application.
//

#include "SQLiteTest2.h"

album last_album;

// Erases `count` lines, including the current line
void eraseLines(int count) {
    if (count > 0) {
        std::cout << "\x1b[2K"; // Delete current line
        // i=1 because we included the first line
        for (int i = 1; i < count; i++) {
            std::cout
            << "\x1b[1A" // Move cursor up one
            << "\x1b[2K"; // Delete the entire line
        }
        std::cout << "\r"; // Resume the cursor at beginning of line
    }
}

static int insert_album(album Album) {
	int insertedid;

	if (Album.title.empty())
		Album.title = L"Unknown Title";

	if (Album.album_artist.empty())
		Album.album_artist = L"Unknown Artist";

	// std::lock_guard<std::mutex> lock(database_in_use);
	insertedid = storage.insert(Album);
	return insertedid;
}

static int insert_track (track Track, album Album) {
	int insertedid;

	if (Track.title.empty())
		Track.title = fs::path(Track.location).filename().wstring();
	
	if (compare(Album, last_album) == false) {
		// database_in_use.lock();
		auto results = storage.select(&album::id, where((c(&album::title) == Album.title) && (c(&album::album_artist) == Album.album_artist) && (c(&album::release_year) == Album.release_year)));
		// database_in_use.unlock();

		if (results.size() == 0) {
			int albumid = insert_album(Album);
			Album.id = albumid;
			last_album = Album;
		} else {
			Album.id = results[0];
		}
	} else {
		Album.id = last_album.id;
	}

	Track.album_id = Album.id;

	// std::lock_guard<std::mutex> lock(database_in_use);
	insertedid = storage.insert(Track);
	return insertedid;
}


int main() {
	std::cout << "Building Database...\n\n";

	/*
	album spire{0, "Slay the Spire", "Clark Aboud", 2018, "2018-06-15"};
	auto insertedid = storage.insert(spire);
	std::cout << "Inserted Id = " << insertedid << "\n";
	spire.id = insertedid;
	track exordium{0, 0, "Exordium", "Clark Aboud", 0, "", 2, 25, 1, 1, "[no label]", "010 Game Soundtrack", "Game Soundtrack", "H:/Music/010 Game Soundtrack/Game Soundtrack/Slay the Spire/01-002 - Clark Aboud - Exordium.flac"};
	insertedid = storage.insert(exordium);
	std::cout << "Inserted Id = " << insertedid << "\n";
	exordium.id = insertedid;

	album spire;

	TagLib::FileRef f("01-002 - Clark Aboud - Exordium.flac");

	track exordium{
		0,
		0,
		f.tag()->title().toCString(),
		f.tag()->artist().toCString(),
		f.properties()["ORIGINALDATE"].toString().toInt(),
		f.properties()["ORIGINALDATE"].toString().toCString(),
		f.tag()->track(),
		f.properties()["TRACKTOTAL"].toString().toInt(),
		f.properties()["DISCNUMBER"].toString().toInt(),
		f.properties()["DISCTOTAL"].toString().toInt(),
		f.properties()["ORGANIZATION"].toString().toCString(),
		f.tag()->genre().toCString(),
		f.properties()["CONTENTGROUP"].toString().toCString(),
		"H:\\Music\\010 Game Soundtrack\\Game Soundtrack\\Slay the Spire\\01-002 - Clark Aboud - Exordium.flac"
	};

	f = TagLib::FileRef("01-003 - Clark Aboud - Battle Trance.flac");

	track battle_trance {
		0,
		0,
		f.tag()->title().toCString(),
		f.tag()->artist().toCString(),
		f.properties()["ORIGINALDATE"].toString().toInt(),
		f.properties()["ORIGINALDATE"].toString().toCString(),
		f.tag()->track(),
		f.properties()["TRACKTOTAL"].toString().toInt(),
		f.properties()["DISCNUMBER"].toString().toInt(),
		f.properties()["DISCTOTAL"].toString().toInt(),
		f.properties()["ORGANIZATION"].toString().toCString(),
		f.tag()->genre().toCString(),
		f.properties()["CONTENTGROUP"].toString().toCString(),
		"H:\\Music\\010 Game Soundtrack\\Game Soundtrack\\Slay the Spire\\01-003 - Clark Aboud - Battle Trance.flac"
	};

	insert_track(exordium, spire);
	insert_track(battle_trance, spire);

	for (const auto& dirEntry : fs::recursive_directory_iterator("H:\\Music\\010 Game Soundtrack")) {

		// std::cout << dirEntry.path().native() << std::endl;

		if ((dirEntry.path().extension() != ".flac") && (dirEntry.path().extension() != ".mp3")) continue;

		TagLib::FileRef f(dirEntry.path().c_str());

		// std::cout 
		// 	<< f.properties()["ORGANIZATION"].toString() << " - "
		// 	<< f.properties()["ALBUMARTIST"].toString() << " - "
		// 	<< f.tag()->album().toWString() << " - "
		// 	<< f.properties()["DISCNUMBER"].toString() << " - "
		// 	<< f.tag()->track() << " - "
		// 	<< f.tag()->artist().toWString() << " - "
		// 	<< f.tag()->title().toWString() << " - "
		// 	<< std::endl;
		

	}
	*/

	storage.remove_all<track>();
	storage.remove_all<album>();

	int i = 0;

	for (const auto& dirEntry : fs::recursive_directory_iterator(fs::current_path())) {
		

		i++;
		eraseLines(2);
		std::cout << i << std::endl;

		fs::path palm = dirEntry.path();
		// std::string palm_string = palm.string();

		if ((palm.extension() != ".flac") && (palm.extension() != ".mp3")) continue;

		TagLib::FileRef f(palm.c_str());
		
		// std::cout << palm.string() << std::endl;

		track current_track {
			0,
			0,
			f.tag()->title().toWString(),
			f.tag()->artist().toWString(),
			f.properties()["ORIGINALDATE"].toString().toInt(),
			f.properties()["ORIGINALDATE"].toString().toCString(),
			f.tag()->track(),
			f.properties()["TRACKTOTAL"].toString().toInt(),
			f.properties()["DISCNUMBER"].toString().toInt(),
			f.properties()["DISCTOTAL"].toString().toInt(),
			f.properties()["ORGANIZATION"].toString().toWString(),
			f.tag()->genre().toCString(),
			f.properties()["CONTENTGROUP"].toString().toCString(),
			palm.wstring()
		};

		album current_album{
			0,
			f.tag()->album().toWString(),
			f.properties()["ALBUMARTIST"].toString().toWString(),
			f.tag()->year(),
			f.properties()["DATE"].toString().toCString(),
		};

		insert_track(current_track, current_album);
	}


	return 0;
}

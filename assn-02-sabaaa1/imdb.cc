#include <sys/types.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <unistd.h>
#include "imdb.h"
using namespace std;
const char *const imdb::kActorFileName = "actordata";
const char *const imdb::kMovieFileName = "moviedata";

imdb::imdb(const string& directory)
{
  const string actorFileName = directory + "/" + kActorFileName;
  const string movieFileName = directory + "/" + kMovieFileName;
  
  actorFile = acquireFileMap(actorFileName, actorInfo);
  movieFile = acquireFileMap(movieFileName, movieInfo);
}

bool imdb::good() const
{
  return !( (actorInfo.fd == -1) || 
            (movieInfo.fd == -1) ); 
}
bool imdb::getCredits(const string& player, vector<film>& films) const
{
    int* actorNumPtr = ((int *) actorFile);
    int actorNum = *actorNumPtr;
    int *offsets = (int *)((char *)actorFile + sizeof(int));
    int lhs = 0, rhs = actorNum - 1;
    while (lhs <= rhs) {     
        films.clear();
        int mid = (lhs + rhs) / 2;
        char* tmp = (char*)actorFile + offsets[mid];
        string actorName;
        while (*tmp != '\0') {
            actorName += *tmp;
            tmp++;
        }
        if (actorName == player) {
            int numMoviesOffset = player.size() + 1;
            if (numMoviesOffset & 1) {
                numMoviesOffset++; 
            }
            short numMovies = *((short *) ((char *) actorFile + offsets[mid] + numMoviesOffset));
            int moviesOffset;
            if ((numMoviesOffset + 2) % 4 == 0) {
                moviesOffset = 2;
            } else {
                moviesOffset = 4;
            }
            for (int i = 0; i < numMovies; i++) {
                film currFilm;
                int movieOffset = *((int *)((char *)actorFile + offsets[mid] + numMoviesOffset + moviesOffset) + i);
                string movieTitle = ( char *)movieFile + movieOffset;
                currFilm.title = movieTitle;
                int movieYear = 1900 + *((char *)movieFile + movieOffset + movieTitle.size() + 1);
                currFilm.year = movieYear;
                films.push_back(currFilm);
            }
            return true;
        } else if (actorName < player) {
            lhs = mid + 1;
        } else {
            rhs = mid - 1;
        }
    }
    return false; 
}

bool imdb::getCast(const film& movie, vector<string>& players) const
{
    int *numMoviesPtr = ((int *) movieFile);
    int numMovies = *numMoviesPtr;
    int *offsets = (int *)((char *)movieFile + sizeof(int));

    int lhs = 0, rhs = numMovies - 1;
    while (lhs <= rhs) {
        int mid = (lhs + rhs) / 2;
        char* moviePtr = (char*)movieFile + offsets[mid];
        string movieTitle;
        while (*moviePtr != '\0') {
            movieTitle += *moviePtr;
            moviePtr++;
        }
        int movieYear = 1900 + *((char *)(moviePtr + 1));
        film currentMovie;
        currentMovie.title = movieTitle;
        currentMovie.year = movieYear;

        if (currentMovie == movie) {
            players.clear();
            int actorNumOffset = movie.title.size() + 2;
            if (actorNumOffset & 1) actorNumOffset++; 
            int actorNum = *((short *)((char *)movieFile + offsets[mid] + actorNumOffset));
            int actorsOffset;
            if ((actorNumOffset + 2) % 4 == 0) {
                actorsOffset = 2;
            } else {
                actorsOffset = 4;
            }
            for (int i = 0; i < actorNum; i++) {
                int actorOffset = *((int *)((char *)movieFile + offsets[mid] + actorNumOffset + actorsOffset) + i);
                string actorName = (const char *)actorFile + actorOffset;
                players.push_back(actorName);
            }
            return true;
        } else if (currentMovie < movie) {
            lhs = mid + 1;
        } else {
            rhs = mid - 1;
        }
    }
    return false; 
}
imdb::~imdb()
{
  releaseFileMap(actorInfo);
  releaseFileMap(movieInfo);
}

// ignore everything below... it's all UNIXy stuff in place to make a file look like
// an array of bytes in RAM.. 
const void *imdb::acquireFileMap(const string& fileName, struct fileInfo& info)
{
  struct stat stats;
  stat(fileName.c_str(), &stats);
  info.fileSize = stats.st_size;
  info.fd = open(fileName.c_str(), O_RDONLY);
  return info.fileMap = mmap(0, info.fileSize, PROT_READ, MAP_SHARED, info.fd, 0);
}

void imdb::releaseFileMap(struct fileInfo& info)
{
  if (info.fileMap != NULL) munmap((char *) info.fileMap, info.fileSize);
  if (info.fd != -1) close(info.fd);
}
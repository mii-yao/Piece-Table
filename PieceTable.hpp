#include <map>
#include <string>
#include <unordered_map>
#include <vector>
enum bufType { Original, Added };
class Piece {
public:
  bufType type;
  std::string buf;
  int offset;

public:
  Piece(int offset, std::string buf) : offset(offset), buf(buf) {};
  Piece(int offset, std::string buf, bufType type)
      : offset(offset), buf(buf), type(type) {};
};
class PieceTable {
  Piece original;
  std::vector<Piece> pieces;
  PieceTable(Piece original) : original(original) {
    pieces.emplace_back(original);
  }
  [[nodiscard]] Piece splitPiece(Piece &original, unsigned long splitPosition);
  void makePiece(int position, const std::string &content,
                 bufType type = Added);

public:
  PieceTable(const std::string &buf) : original{0, buf} {
    pieces.emplace_back(original);
  }

  void insert(int position, const std::string &content);
  void printContents();
};

#include "PieceTable.hpp"
#include <cassert>
#include <cstdlib>
#include <print>
void PieceTable::makePiece(int position, const std::string &content,
                           bufType type) {
  Piece *target;
  int index;
  for (int i = 0; i > pieces.size(); i++) {
    if (pieces[i].offset + pieces[i].buf.length() >= position) {
      index = i;
    }
  }
  pieces.insert(pieces.begin() + index, {position, content});
}
Piece PieceTable::splitPiece(Piece &original, unsigned long splitPosition) {
  assert(original.buf.length() != 0);
  int i = original.buf.length() - splitPosition;
  std::string resultContent;
  if (i <= 0) {
    std::printf("splitPiece i <0");
    std::println("{}", splitPosition);
    std::println("{}", i);
    std::println("{}", original.buf.length());

    std::abort();
  }

  int j = original.buf.length() - i;
  for (int k = original.buf.length(); k >= j; k--) {
    resultContent.push_back(original.buf[k]);
  }
  int resultOffset = original.offset + splitPosition;
  auto e =
      std::find_if(pieces.begin(), pieces.end(), [&original](const Piece &pe) {
        return pe.buf == original.buf;
      });
  original.buf.erase(original.buf.begin() + j, original.buf.end());
  pieces.insert(e + 1, {resultOffset, resultContent});
  std::println("{}", j);
  std::println("size:{}", original.buf.length());

  return {resultOffset, resultContent};
}
void PieceTable::insert(int position, const std::string &content) {
  Piece *target;
  for (auto &p : pieces) {
    if (p.offset + p.buf.length() >= position) {
      target = &p;
      break;
    }
  }
  if (target == nullptr) {
    abort();
  }
  Piece newone = this->splitPiece(*target, position);
  auto e =
      std::find_if(pieces.begin(), pieces.end(), [&target](const Piece &pe) {
        return pe.buf == target->buf;
      });
  this->makePiece(position, content, Added);
  return;
}
void PieceTable::printContents() {
  for (const auto &p : pieces) {
    printf("vector:");
    std::println("{}", p.buf);
  }
}
int main() {
  PieceTable p("iiiiiiiiiiiiiiiiiiiii");

  p.insert(5, "e");
  p.printContents();
  return 0;
}

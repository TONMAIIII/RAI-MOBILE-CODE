void AddPATH(char dir) {
  if (pathLength < MAX_PATH) {
    path[pathLength] = dir;
    pathLength++;
  }
}

void Cal_LSRB_ALGORITHM() {
  shortPathLength = 0;
  for (int i = 0; i < pathLength; i++) {
    shortPATH[shortPathLength++] = path[i];
    if (shortPathLength >= 3) {
      char a = shortPATH[shortPathLength - 3];
      char b = shortPATH[shortPathLength - 2];
      char c = shortPATH[shortPathLength - 1];
      char newPath = 0;

      if (a == 'L' && b == 'B' && c == 'L') newPath = 'F';
      else if (a == 'L' && b == 'B' && c == 'F') newPath = 'R';
      else if (a == 'L' && b == 'B' && c == 'R') newPath = 'B';
      else if (a == 'F' && b == 'B' && c == 'L') newPath = 'R';
      else if (a == 'F' && b == 'B' && c == 'F') newPath = 'B';
      else if (a == 'F' && b == 'B' && c == 'R') newPath = 'L';
      else if (a == 'R' && b == 'B' && c == 'L') newPath = 'B';
      else if (a == 'R' && b == 'B' && c == 'F') newPath = 'L';
      else if (a == 'R' && b == 'B' && c == 'R') newPath = 'F';

      if (newPath != 0) { shortPathLength -= 3; shortPATH[shortPathLength++] = newPath; }
    }
  }
}

void scanMaze() {
  while (true) {
    if ((b(0) && b(1)) || (b(3) && b(4))) {
      if (b(0) && b(1) && w(3) && w(4)) { LL(30); AddPATH('L'); }
      else if (b(0) && b(4)) {
        FF(60);
        if (b(0) && b(4)) {
          FF(150); move(0, 0, 0);
          break;
        }
        else { LL(0); AddPATH('L'); }
      }
      else if (w(0) && w(1) && b(3) && b(4)) {
        FF(60);
        if (b(1) || b(2) || b(3)) { pidTime(BaseSpeed, Kp, Kd, 200); AddPATH('F'); }
        else { RR(0); AddPATH('R'); }
      }
    }
    else if (w(0) && w(1) && w(2) && w(3) && w(4)) { Uturn(); AddPATH('B'); }
    pid(BaseSpeed, Kp, Kd);
  }
  Cal_LSRB_ALGORITHM();
  return;
}

void runMazePATH() {
  int pathIdx = 0;
  while (true) {
    if ((b(0) && b(1)) || (b(3) && b(4))) {
      if (pathIdx >= shortPathLength) { FF(150); move(0, 0, 0); return; }

      char dir = shortPATH[pathIdx];
      pathIdx++;

      if (dir == 'L') LL(60);
      else if (dir == 'R') RR(60);
      else if (dir == 'F') FF(60);
      else if (dir == 'B') Uturn();
    }
    pid(BaseSpeed, Kp, Kd);
  }
}
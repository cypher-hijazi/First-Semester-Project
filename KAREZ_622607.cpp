#include <iostream>
#include <iomanip>

using namespace std;

const long long RNG_MULT = 48271;
const long long RNG_MOD = 2147483647;
const long long SIG_MOD = 1000000007;
const long long SIG_BASE = 31;
const int WARMUP_CALLS = 10;
const int PARAM_COUNT = 13;
const int LINE_BUF_SIZE = 101;
const long long MAX_ID = 999999;

const int P_N = 0;
const int P_PCT = 1;
const int P_VAR = 2;
const int P_M = 3;
const int P_Q = 4;
const int P_R = 5;
const int P_C = 6;
const int P_SM = 7;
const int P_DIR = 8;
const int P_KW = 9;
const int P_KB = 10;
const int P_NR = 11;
const int P_K = 12;

const int MAX_MOHALLAS = 18;
const int CODE_LEN = 7;
const int TYPE_H = 1;
const int TYPE_S = 2;
const int TYPE_R = 3;
const int TYPE_F = 4;
const int LITRES_H = 120;
const int LITRES_S = 20;
const int LITRES_R = 75;
const int LITRES_F = 3000;
const int QUERY_COUNT = 3;
const long long SEARCH_X2 = 50000;
const long long SEARCH_X3 = 250000;
const int MAX_REQUESTS = 15;
const int MAX_GRID = 25;
const int MAX_BASINS = MAX_GRID * MAX_GRID;
const int CELL_NORMAL = 0;
const int CELL_WELL = 1;
const int CELL_ROCK = 2;
const int RAIN_LITRES_PER_MM = 200;
const int MAX_RES = 10;
const int MAX_PIPES = MAX_RES * (MAX_RES - 1) / 2;
const long long WALK_MOD = 1000003;
const int MAX_WORDS = 26;
const int WORD_LEN = 32;
const int MAX_REPORT_LEN = 800;
const int SMS_MAX_CHARS = 160;
const long long REPORT_HASH_BASE = 131;
const int PART_SIG_COUNT = 7;

const int CMD_UNKNOWN = 0;
const int CMD_ID = 1;
const int CMD_PARAM = 2;
const int CMD_PEOPLE = 3;
const int CMD_SHARE = 4;
const int CMD_TANKER = 5;
const int CMD_MAP = 6;
const int CMD_PIPES = 7;
const int CMD_REPORT = 8;
const int CMD_FIND = 9;
const int CMD_TESTMAP = 10;
const int CMD_TESTPIPES = 11;
const int CMD_ALL = 12;
const int CMD_SIGN = 13;
const int CMD_HELP = 14;
const int CMD_QUIT = 15;

void printHeader();
int strLength(const char text[]);
bool strEquals(const char a[], const char b[]);
int strCompare(const char a[], const char b[]);
void strCopy(char dst[], const char src[]);
void toUpperStr(char text[]);
int splitWords(const char line[], char words[][WORD_LEN], int maxWords);
bool parseNonNegInt(const char text[], int start, int end, long long& value);
bool parseIdLine(const char line[], long long& id);
long long nextRandom(long long& state);
long long rnd(long long& state, long long lo, long long hi);
void startPart(long long& state, long long id, int partNum);
void addToSignature(long long& sig, long long value);
void computeParameters(long long id, long long params[]);
long long computeP0Signature(const long long params[]);
void printParameters(long long id, const long long params[], long long p0Sig);
void printRngCheck(long long id);
long long runPart0(long long id, long long params[], bool showOutput);
char typeLetter(int typeNum);
int typeLitresPerUnit(int typeNum);
void typeSizeRange(int typeNum, int& lo, int& hi);
void buildMohallaCode(long long& state, char code[]);
bool codeExistsBefore(const char mCode[][CODE_LEN], int count, const char candidate[]);
void generateMohallas(long long id, int n, int mType[], int mSize[], char mCode[][CODE_LEN], int mRow[], int mCol[], long long mDemand[], long long& totalDemand);
long long computeP1Signature(int n, const int mType[], const int mSize[], const char mCode[][CODE_LEN], const int mRow[], const int mCol[], const long long mDemand[], long long totalDemand);
void printTypeSummaries(int n, const int mType[], const long long mDemand[]);
void printPart1(int n, const int mType[], const int mSize[], const char mCode[][CODE_LEN], const int mRow[], const int mCol[], const long long mDemand[], long long totalDemand, long long p1Sig);
long long runPart1(long long id, int n, bool showOutput);
bool policyABefore(int idxA, int idxB, int var, const int mType[], const long long mDemand[]);
void sortPolicyAOrder(int n, int var, const int mType[], const long long mDemand[], int order[]);
void runPolicyA(int n, int var, const int mType[], const long long mDemand[], long long availWater, int order[], long long allocA[]);
void runPolicyB(int count, const long long demands[], long long totalDem, long long availWater, long long allocB[]);
void runPolicyC(int n, const int mType[], const long long mDemand[], long long availWater, long long allocC[]);
void computeMeasures(int n, const long long mDemand[], const long long alloc[], int meas[]);
void sortDemandsAsc(int n, const long long mDemand[], long long sortedDem[]);
int binaryCountLeq(int n, const long long sortedDem[], long long x, int& comps);
int linearCountLeq(int n, const long long sortedDem[], long long x, int& comps);
long long computeP2Signature(int n, long long availWater, const long long allocA[], const long long allocB[], const int measA[], const int measB[], const long long xVals[], const int ansVals[], const int binComps[], const int linComps[]);
void printPart2(int n, long long availWater, const int orderA[], const long long mDemand[], const long long allocA[], const long long allocB[], const long long allocC[], const int measA[], const int measB[], const int measC[], const long long xVals[], const int ansVals[], const int binComps[], const int linComps[], long long p2Sig);
long long runPart2(int n, int pct, int var, const int mType[], const long long mDemand[], long long totalDemand, bool showOutput);
void generateRequests(long long id, int m, long long reqSize[], int reqPrio[]);
bool isBetterGroup(int curPrio, long long curLitres, int bestPrio, long long bestLitres);
void searchTankerRec(int idx, int m, long long capQ, const long long reqSize[], const int reqPrio[], const int suffixPrio[], int version, int curPrio, long long curLitres, int curTaken[], int& bestPrio, long long& bestLitres, int bestTaken[], long long& callCount);
void solveTankerVersion(int m, long long capQ, const long long reqSize[], const int reqPrio[], int version, int& bestPrio, long long& bestLitres, int bestTaken[], long long& callCount);
bool groupsMatch(int m, const int a[], const int b[]);
long long computeP3Signature(int m, const long long reqSize[], const int reqPrio[], const int bestTaken[], int bestPrio, long long bestLitres, const long long calls[], long long q4, const int smallTaken[], int smallPrio, long long smallLitres, long long smallCalls);
void printPart3(int m, long long capQ, const long long reqSize[], const int reqPrio[], const int bestTaken[], int bestPrio, long long bestLitres, const long long calls[], bool allSame, long long q4, const int smallTaken[], int smallPrio, long long smallLitres, long long smallCalls, long long p3Sig);
long long runPart3(long long id, int m, long long capQ, bool showOutput);
int myAbs(int x);
void smoothHeightMap(int rows, int cols, int smRounds, int h[][MAX_GRID]);
void placeFeatures(long long& state, int rows, int cols, int count, int kind, int cellKind[][MAX_GRID]);
void buildValleyMap(long long id, int rows, int cols, int smRounds, int kw, int kb, int h[][MAX_GRID], int cellKind[][MAX_GRID], int rain[][MAX_GRID]);
void getDirPattern(int dirOrder, int dr[], int dc[], char sym[]);
bool nextFlowStep(int r, int c, int rows, int cols, int dirOrder, const int h[][MAX_GRID], const int cellKind[][MAX_GRID], int& nextR, int& nextC, char& flowSym);
void findSinkMemo(int r, int c, int rows, int cols, int dirOrder, const int h[][MAX_GRID], const int cellKind[][MAX_GRID], int memoR[][MAX_GRID], int memoC[][MAX_GRID], int& sinkR, int& sinkC, long long& calls);
void findSinkNoMemo(int r, int c, int rows, int cols, int dirOrder, const int h[][MAX_GRID], const int cellKind[][MAX_GRID], int& sinkR, int& sinkC, long long& calls);
char basinLabel(int index);
void sortBasins(int basinCount, int basinR[], int basinC[], int basinHeight[], int basinIsWell[], int basinCells[], long long basinWater[]);
void addCellToBasin(int r, int c, int sr, int sc, const int h[][MAX_GRID], const int cellKind[][MAX_GRID], const int rain[][MAX_GRID], int& basinCount, int basinR[], int basinC[], int basinHeight[], int basinIsWell[], int basinCells[], long long basinWater[]);
void computeFlowsAndSinks(int rows, int cols, int dirOrder, const int h[][MAX_GRID], const int cellKind[][MAX_GRID], const int rain[][MAX_GRID], char flowMap[][MAX_GRID], int cellSinkR[][MAX_GRID], int cellSinkC[][MAX_GRID], int& basinCount, int basinR[], int basinC[], int basinHeight[], int basinIsWell[], int basinCells[], long long basinWater[], long long& callsMemo, long long& callsNoMemo);
void fillBasinMap(int rows, int cols, const int cellKind[][MAX_GRID], const int cellSinkR[][MAX_GRID], const int cellSinkC[][MAX_GRID], int basinCount, const int basinR[], const int basinC[], char basinMap[][MAX_GRID]);
long long computeP4Signature(int rows, int cols, const int h[][MAX_GRID], const char basinMap[][MAX_GRID], int basinCount, const int basinR[], const int basinC[], const int basinCells[], const long long basinWater[], long long callsMemo, long long callsNoMemo);
void printPart4Maps(int rows, int cols, const int h[][MAX_GRID], const char flowMap[][MAX_GRID], const char basinMap[][MAX_GRID], bool showHeights);
void printPart4Summary(int basinCount, const int basinR[], const int basinC[], const int basinHeight[], const int basinIsWell[], const int basinCells[], const long long basinWater[], long long callsMemo, long long callsNoMemo, long long p4Sig, bool showSig);
long long runPart4(long long id, int rows, int cols, int smRounds, int dirOrder, int kw, int kb, bool showOutput);
void extractPipeList(int nr, const int adj[][MAX_RES], int pipeU[], int pipeV[], int deg[], int& numPipes);
void buildPipeNetwork(long long id, int nr, int adj[][MAX_RES], int pipeU[], int pipeV[], int deg[], int& numPipes);
void copyMatrixMod(int nr, const long long src[][MAX_RES], long long dst[][MAX_RES]);
void matMultMod(int nr, const long long x[][MAX_RES], const long long y[][MAX_RES], long long out[][MAX_RES], long long& multCount);
void matPowRepeated(int nr, const long long baseA[][MAX_RES], int kWalk, long long wOut[][MAX_RES], long long& multCount);
void matPowRec(int nr, const long long baseA[][MAX_RES], int kWalk, long long wOut[][MAX_RES], long long& multCount);
bool matricesEqual(int nr, const long long x[][MAX_RES], const long long y[][MAX_RES]);
long long detRec(int s, const long long m[][MAX_RES], long long& detCalls);
long long countPlansKirchhoff(int nr, const int adj[][MAX_RES], const int deg[], long long& detCalls);
void dfsVisitRes(int u, int nr, const int subAdj[][MAX_RES], int visited[]);
void tryPipeGroupsRec(int pipeIdx, int chosenCount, int nr, int numPipes, const int pipeU[], const int pipeV[], int subAdj[][MAX_RES], long long& groupsChecked, long long& plansFound);
long long countPlansByGroups(int nr, int numPipes, const int pipeU[], const int pipeV[], long long& groupsChecked);
long long computeP5Signature(int nr, int numPipes, const int pipeU[], const int pipeV[], const long long wMat[][MAX_RES], long long mult1, long long mult2, long long plansDet, long long detCalls, long long groupsChecked, long long plansGroups);
void printPart5Matrices(int nr, int numPipes, const int pipeU[], const int pipeV[], const int adj[][MAX_RES], const int deg[], const long long a2[][MAX_RES], const long long wMat[][MAX_RES], bool showWalks);
void printPart5Summary(long long mult1, long long mult2, bool walksMatch, long long plansDet, long long detCalls, long long groupsChecked, long long plansGroups, long long p5Sig, bool showAll);
long long runPart5(long long id, int nr, int kWalk, bool showOutput);
void appendUintToBuf(char buf[], int& pos, int num);
void encodeBasinReport(long long id, int rows, int cols, const char basinMap[][MAX_GRID], char report[]);
long long computeReportHash(const char text[]);
bool decodeBasinReport(const char report[], int rows, int cols, const char origMap[][MAX_GRID]);
void computeBasinSupply(int n, const long long mDemand[], const int mRow[], const int mCol[], int rows, int cols, const char basinMap[][MAX_GRID], int basinCount, const long long basinWater[], char mohBasin[], long long mohGets[], long long& delivered, int& cutOffCount, long long& waterLeft);
long long computeP6Signature(int repLen, int smsNeeded, long long hashVal, int n, const char mohBasin[], const long long mohGets[], long long delivered, long long waterLeft);
void printPart6Report(const char report[], int repLen, int smsNeeded, long long hashVal, bool roundTripOk, int n, const char mCode[][CODE_LEN], const char mohBasin[], const long long mDemand[], const long long mohGets[], long long delivered, int cutOffCount, long long waterLeft, long long p6Sig);
long long runPart6(long long id, const long long params[], bool showOutput);
void sortCodesAsc(int n, const char mCode[][CODE_LEN], int order[]);
void runFindCommand(long long id, int n, const char rawCode[]);
bool readTestMapGrid(int rows, int cols, int h[][MAX_GRID], int cellKind[][MAX_GRID], int rain[][MAX_GRID]);
void runTestMapCommand(int dirOrder, const char words[][WORD_LEN], int wordCount);
void runTestPipesCommand(const char words[][WORD_LEN], int wordCount);
void computeAllSignatures(long long id, const long long params[], long long sigs[], bool showOutput);
void printAllSignatures(const long long sigs[]);
int matchCommandId(const char upperCmd[]);
void printHelp();
void dispatchCommand(int cmd, const char words[][WORD_LEN], int wordCount, bool& hasId, long long& id, long long params[], long long sigs[], bool& running);
void runControlRoom();

// Prints the required opening line identifying KAREZ-26 and the student.
// Inputs: none. Outputs: writes the banner line to cout.
void printHeader()
{
    cout << "KAREZ-26 by Muhammad Abdullah Hijazi, CMS ID 622607." << endl;
}

// Finds the length of a null-terminated char array without using cstring.
// Inputs: text (char array). Outputs: returns the number of characters before '\0'.
int strLength(const char text[])
{
    int len = 0;
    while (text[len] != '\0')
    {
        len++;
    }
    return len;
}

// Checks whether two null-terminated char arrays contain the exact same characters.
// Inputs: a, b (char arrays). Outputs: returns true if identical, false otherwise.
bool strEquals(const char a[], const char b[])
{
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0')
    {
        if (a[i] != b[i])
        {
            return false;
        }
        i++;
    }
    return a[i] == b[i];
}

// Converts digits in text[start..end-1] (1 to 9 digits) into a non-negative integer.
// Inputs: text, start index, end index, value (by reference). Outputs: returns true if valid and writes value.
bool parseNonNegInt(const char text[], int start, int end, long long& value)
{
    int len = end - start;
    // Reject empty tokens or numbers longer than 9 digits per Section 8.1 rules.
    if (len <= 0 || len > 9)
    {
        return false;
    }
    long long result = 0;
    for (int i = start; i < end; i++)
    {
        if (text[i] < '0' || text[i] > '9')
        {
            return false;
        }
        result = result * 10 + (text[i] - '0');
    }
    value = result;
    return true;
}

// Trims surrounding whitespace from a line and parses a valid 6-digit ID (0..999999).
// Inputs: line (char array), id (by reference). Outputs: returns true if valid and updates id; prints error otherwise.
bool parseIdLine(const char line[], long long& id)
{
    int len = strLength(line);
    int start = 0;
    int end = len;
    // Trim spaces, tabs, and '\r' so Windows-formatted input files parse cleanly.
    while (start < end && (line[start] == ' ' || line[start] == '\t' || line[start] == '\r'))
    {
        start++;
    }
    while (end > start && (line[end - 1] == ' ' || line[end - 1] == '\t' || line[end - 1] == '\r'))
    {
        end--;
    }
    if (start == end)
    {
        cout << "ERROR: missing value" << endl;
        return false;
    }
    long long parsed = 0;
    if (!parseNonNegInt(line, start, end, parsed))
    {
        cout << "ERROR: bad number" << endl;
        return false;
    }
    if (parsed < 0 || parsed > MAX_ID)
    {
        cout << "ERROR: ID must be from 0 to 999999" << endl;
        return false;
    }
    id = parsed;
    return true;
}

// Advances the deterministic random number generator by one step using 64-bit arithmetic.
// Inputs: state (by reference, long long to avoid overflow). Outputs: updates state and returns it.
long long nextRandom(long long& state)
{
    state = (state * RNG_MULT) % RNG_MOD;
    return state;
}

// Produces a pseudo-random integer in the inclusive range [lo, hi].
// Inputs: state (by reference), lo, hi. Outputs: updates state and returns integer in [lo, hi].
long long rnd(long long& state, long long lo, long long hi)
{
    return lo + nextRandom(state) % (hi - lo + 1);
}

// Initializes the RNG state for a given part and performs 10 warm-up calls.
// Inputs: state (by reference), id, partNum (1, 3, 4, or 5). Outputs: sets and warms up state.
void startPart(long long& state, long long id, int partNum)
{
    state = id * 10 + partNum;
    for (int i = 0; i < WARMUP_CALLS; i++)
    {
        nextRandom(state);
    }
}

// Appends one non-negative value to a rolling signature modulo 1000000007.
// Inputs: sig (by reference), value (>= 0). Outputs: updates sig in place.
void addToSignature(long long& sig, long long value)
{
    sig = (sig * SIG_BASE + value) % SIG_MOD;
}

// Calculates all 13 personal parameters from the student's 6-digit ID.
// Inputs: id, params (output array of size 13). Outputs: fills params[0..12] in table order.
void computeParameters(long long id, long long params[])
{
    params[P_N] = 12 + id % 7;
    params[P_PCT] = 40 + id % 31;
    params[P_VAR] = id % 2;
    params[P_M] = 10 + id % 6;
    params[P_Q] = 12000 + 500 * (id % 13);
    params[P_R] = 12 + id % 5;
    params[P_C] = 16 + (id / 10) % 7;
    params[P_SM] = 5 + (id / 100) % 3;
    params[P_DIR] = id % 8;
    params[P_KW] = 2 + (id / 1000) % 3;
    params[P_KB] = 3 + (id / 10000) % 4;
    params[P_NR] = 6 + (id / 7) % 3;
    params[P_K] = 20 + id % 11;
}

// Computes the Part 0 signature by adding the 13 parameters in table order (N first, K last).
// Inputs: params (array of 13 parameters). Outputs: returns the P0 signature.
long long computeP0Signature(const long long params[])
{
    long long sig = 0;
    for (int i = 0; i < PARAM_COUNT; i++)
    {
        addToSignature(sig, params[i]);
    }
    return sig;
}

// Prints the 6-digit zero-padded ID, all 13 parameters, and the P0 signature.
// Inputs: id, params array, p0Sig. Outputs: writes formatted Part 0 table to cout.
void printParameters(long long id, const long long params[], long long p0Sig)
{
    // Reset setfill back to space so subsequent setw calls do not zero-pad.
    cout << "ID = " << setw(6) << setfill('0') << id << setfill(' ') << endl;
    cout << "N   = " << setw(5) << params[P_N] << "  (number of mohallas)" << endl;
    cout << "PCT = " << setw(5) << params[P_PCT] << "  (percent of demand available)" << endl;
    cout << "VAR = " << setw(5) << params[P_VAR] << "  (rule inside Policy A)" << endl;
    cout << "M   = " << setw(5) << params[P_M] << "  (number of tanker requests)" << endl;
    cout << "Q   = " << setw(5) << params[P_Q] << "  (tanker capacity in litres)" << endl;
    cout << "R   = " << setw(5) << params[P_R] << "  (rows of the map)" << endl;
    cout << "C   = " << setw(5) << params[P_C] << "  (columns of the map)" << endl;
    cout << "SM  = " << setw(5) << params[P_SM] << "  (smoothing rounds)" << endl;
    cout << "DIR = " << setw(5) << params[P_DIR] << "  (direction order)" << endl;
    cout << "KW  = " << setw(5) << params[P_KW] << "  (number of wells)" << endl;
    cout << "KB  = " << setw(5) << params[P_KB] << "  (number of rock cells)" << endl;
    cout << "NR  = " << setw(5) << params[P_NR] << "  (number of reservoirs)" << endl;
    cout << "K   = " << setw(5) << params[P_K] << "  (walk length)" << endl;
    cout << "P0 SIGNATURE = " << p0Sig << endl;
}

// Prints the Part 1 RNG sanity-check numbers (initial state, first draw, and next 3 draws after warm-up).
// Inputs: id. Outputs: writes RNG check lines to cout.
void printRngCheck(long long id)
{
    long long rawState = id * 10 + 1;
    long long firstCall = nextRandom(rawState);
    long long state = 0;
    startPart(state, id, 1);
    long long r1 = nextRandom(state);
    long long r2 = nextRandom(state);
    long long r3 = nextRandom(state);
    cout << "Part 1 initial state = " << (id * 10 + 1) << endl;
    cout << "First nextRandom     = " << firstCall << endl;
    cout << "After 10 warm-ups    = " << r1 << " " << r2 << " " << r3 << endl;
}

// Maps numeric mohalla type (1..4) to its single-letter code (H, S, R, F).
// Inputs: typeNum (1..4). Outputs: returns character H, S, R, or F.
char typeLetter(int typeNum)
{
    if (typeNum == TYPE_H)
    {
        return 'H';
    }
    if (typeNum == TYPE_S)
    {
        return 'S';
    }
    if (typeNum == TYPE_R)
    {
        return 'R';
    }
    return 'F';
}

// Returns daily water demand per size unit for a given mohalla type.
// Inputs: typeNum (1..4). Outputs: returns litres per size unit per day.
int typeLitresPerUnit(int typeNum)
{
    if (typeNum == TYPE_H)
    {
        return LITRES_H;
    }
    if (typeNum == TYPE_S)
    {
        return LITRES_S;
    }
    if (typeNum == TYPE_R)
    {
        return LITRES_R;
    }
    return LITRES_F;
}

// Sets the inclusive size range [lo, hi] for a given mohalla type via reference parameters.
// Inputs: typeNum (1..4), lo (by ref), hi (by ref). Outputs: updates lo and hi.
void typeSizeRange(int typeNum, int& lo, int& hi)
{
    if (typeNum == TYPE_H)
    {
        lo = 50;
        hi = 400;
    }
    else if (typeNum == TYPE_S)
    {
        lo = 200;
        hi = 1500;
    }
    else if (typeNum == TYPE_R)
    {
        lo = 300;
        hi = 6000;
    }
    else
    {
        lo = 5;
        hi = 60;
    }
}

// Draws two capital letters and a 3-digit number to form a mohalla code like KD-417.
// Inputs: state (by ref), code (char array of size 7). Outputs: fills code[0..6] and advances state.
void buildMohallaCode(long long& state, char code[])
{
    char l1 = (char)('A' + rnd(state, 0, 25));
    char l2 = (char)('A' + rnd(state, 0, 25));
    int num = (int)rnd(state, 100, 999);
    code[0] = l1;
    code[1] = l2;
    code[2] = '-';
    code[3] = (char)('0' + (num / 100));
    code[4] = (char)('0' + ((num / 10) % 10));
    code[5] = (char)('0' + (num % 10));
    code[6] = '\0';
}

// Checks if candidate code already matches any mohalla generated before index count.
// Inputs: mCode (2D char array), count, candidate. Outputs: returns true if duplicate found.
bool codeExistsBefore(const char mCode[][CODE_LEN], int count, const char candidate[])
{
    for (int i = 0; i < count; i++)
    {
        if (strEquals(mCode[i], candidate))
        {
            return true;
        }
    }
    return false;
}

// Generates all N mohallas for Part 1 in exact RNG draw order and sums total demand D.
// Inputs: id, n, output arrays for type/size/code/row/col/demand, totalDemand (by ref). Outputs: fills arrays and totalDemand.
void generateMohallas(long long id, int n, int mType[], int mSize[], char mCode[][CODE_LEN], int mRow[], int mCol[], long long mDemand[], long long& totalDemand)
{
    long long state = 0;
    startPart(state, id, 1);
    totalDemand = 0;
    for (int i = 0; i < n; i++)
    {
        int t = (int)rnd(state, 1, 100);
        if (t <= 8)
        {
            mType[i] = TYPE_H;
        }
        else if (t <= 20)
        {
            mType[i] = TYPE_S;
        }
        else if (t <= 40)
        {
            mType[i] = TYPE_F;
        }
        else
        {
            mType[i] = TYPE_R;
        }
        int lo = 0;
        int hi = 0;
        typeSizeRange(mType[i], lo, hi);
        mSize[i] = (int)rnd(state, lo, hi);
        // Redraw all 3 code components until the code is unique among earlier mohallas.
        do
        {
            buildMohallaCode(state, mCode[i]);
        }
        while (codeExistsBefore(mCode, i, mCode[i]));
        mRow[i] = (int)rnd(state, 0, 99);
        mCol[i] = (int)rnd(state, 0, 99);
        mDemand[i] = (long long)mSize[i] * typeLitresPerUnit(mType[i]);
        totalDemand += mDemand[i];
    }
}

// Computes the P1 signature over mohallas 1..N followed by total demand D.
// Inputs: n, mohalla arrays, totalDemand. Outputs: returns P1 signature modulo 1000000007.
long long computeP1Signature(int n, const int mType[], const int mSize[], const char mCode[][CODE_LEN], const int mRow[], const int mCol[], const long long mDemand[], long long totalDemand)
{
    long long sig = 0;
    for (int i = 0; i < n; i++)
    {
        addToSignature(sig, mType[i]);
        addToSignature(sig, mSize[i]);
        for (int k = 0; k < 6; k++)
        {
            addToSignature(sig, (long long)mCode[i][k]);
        }
        addToSignature(sig, mRow[i]);
        addToSignature(sig, mCol[i]);
        addToSignature(sig, mDemand[i]);
    }
    addToSignature(sig, totalDemand);
    return sig;
}

// Counts mohallas and sums water demand per type in order H, S, R, F.
// Inputs: n, mType, mDemand. Outputs: prints the 4 per-type summary lines to cout.
void printTypeSummaries(int n, const int mType[], const long long mDemand[])
{
    int order[4] = {TYPE_H, TYPE_S, TYPE_R, TYPE_F};
    for (int k = 0; k < 4; k++)
    {
        int cnt = 0;
        long long sumDem = 0;
        for (int i = 0; i < n; i++)
        {
            if (mType[i] == order[k])
            {
                cnt++;
                sumDem += mDemand[i];
            }
        }
        cout << "Type " << typeLetter(order[k]) << ": count = " << setw(2) << cnt << ", total demand = " << sumDem << endl;
    }
}

// Prints the complete Part 1 (PEOPLE) output: mohalla table, type summaries, total D, and P1 signature.
// Inputs: n, mohalla arrays, totalDemand, p1Sig. Outputs: writes Part 1 report to cout.
void printPart1(int n, const int mType[], const int mSize[], const char mCode[][CODE_LEN], const int mRow[], const int mCol[], const long long mDemand[], long long totalDemand, long long p1Sig)
{
    cout << "--- PART 1: PEOPLE OF THE VALLEY ---" << endl;
    cout << setw(4) << "No." << setw(9) << "Code" << setw(6) << "Type" << setw(7) << "Size" << setw(12) << "Demand" << "  Location" << endl;
    for (int i = 0; i < n; i++)
    {
        cout << setw(4) << (i + 1) << setw(9) << mCode[i] << setw(6) << typeLetter(mType[i]) << setw(7) << mSize[i] << setw(12) << mDemand[i] << "  (" << mRow[i] << ", " << mCol[i] << ")" << endl;
    }
    printTypeSummaries(n, mType, mDemand);
    cout << "Total demand D = " << totalDemand << endl;
    cout << "P1 SIGNATURE = " << p1Sig << endl;
}

// Compares two mohallas according to Policy A serving priority rules.
// Inputs: idxA, idxB, var (0 or 1), mType array, mDemand array. Outputs: returns true if idxA is served before idxB.
bool policyABefore(int idxA, int idxB, int var, const int mType[], const long long mDemand[])
{
    if (mType[idxA] != mType[idxB])
    {
        return mType[idxA] < mType[idxB];
    }
    if (mDemand[idxA] != mDemand[idxB])
    {
        if (var == 0)
        {
            return mDemand[idxA] < mDemand[idxB];
        }
        return mDemand[idxA] > mDemand[idxB];
    }
    return idxA < idxB;
}

// Sorts mohalla indices 0..n-1 into Policy A serving order using selection sort.
// Inputs: n, var, mType, mDemand, order (output array). Outputs: fills order[0..n-1] without altering original arrays.
void sortPolicyAOrder(int n, int var, const int mType[], const long long mDemand[], int order[])
{
    for (int i = 0; i < n; i++)
    {
        order[i] = i;
    }
    for (int i = 0; i < n - 1; i++)
    {
        int best = i;
        for (int j = i + 1; j < n; j++)
        {
            if (policyABefore(order[j], order[best], var, mType, mDemand))
            {
                best = j;
            }
        }
        int temp = order[i];
        order[i] = order[best];
        order[best] = temp;
    }
}

// Allocates available water greedily along Policy A serving order.
// Inputs: n, var, mType, mDemand, availWater, order (output), allocA (output). Outputs: fills order and allocA.
void runPolicyA(int n, int var, const int mType[], const long long mDemand[], long long availWater, int order[], long long allocA[])
{
    sortPolicyAOrder(n, var, mType, mDemand, order);
    long long waterLeft = availWater;
    for (int k = 0; k < n; k++)
    {
        int idx = order[k];
        if (waterLeft >= mDemand[idx])
        {
            allocA[idx] = mDemand[idx];
            waterLeft -= mDemand[idx];
        }
        else
        {
            allocA[idx] = waterLeft;
            waterLeft = 0;
        }
    }
}

// Distributes availWater across count demands using Policy B (largest remainder method).
// Inputs: count, demands, totalDem, availWater, allocB (output). Outputs: fills allocB[0..count-1].
void runPolicyB(int count, const long long demands[], long long totalDem, long long availWater, long long allocB[])
{
    long long rem[MAX_MOHALLAS];
    int used[MAX_MOHALLAS];
    long long sumBase = 0;
    for (int i = 0; i < count; i++)
    {
        allocB[i] = (availWater * demands[i]) / totalDem;
        rem[i] = (availWater * demands[i]) % totalDem;
        used[i] = 0;
        sumBase += allocB[i];
    }
    long long left = availWater - sumBase;
    for (long long k = 0; k < left; k++)
    {
        int bestIdx = -1;
        for (int i = 0; i < count; i++)
        {
            if (used[i] == 0 && (bestIdx == -1 || rem[i] > rem[bestIdx]))
            {
                bestIdx = i;
            }
        }
        if (bestIdx == -1)
        {
            break;
        }
        allocB[bestIdx] += 1;
        used[bestIdx] = 1;
    }
}

// Allocates water under Policy C: serve Hospitals then Schools first, then share remainder by Policy B.
// Inputs: n, mType, mDemand, availWater, allocC (output). Outputs: fills allocC[0..n-1] summing to availWater.
void runPolicyC(int n, const int mType[], const long long mDemand[], long long availWater, long long allocC[])
{
    long long waterLeft = availWater;
    for (int i = 0; i < n; i++)
    {
        allocC[i] = 0;
    }
    // Stage 1: satisfy essential public services (H first, then S) up to available water.
    for (int target = TYPE_H; target <= TYPE_S; target++)
    {
        for (int i = 0; i < n; i++)
        {
            if (mType[i] == target)
            {
                long long give = (waterLeft >= mDemand[i]) ? mDemand[i] : waterLeft;
                allocC[i] = give;
                waterLeft -= give;
            }
        }
    }
    // Stage 2: share all remaining water fairly across R and F mohallas via Policy B.
    int restIdx[MAX_MOHALLAS];
    long long restDem[MAX_MOHALLAS];
    long long restAlloc[MAX_MOHALLAS];
    int restCount = 0;
    long long restTotal = 0;
    for (int i = 0; i < n; i++)
    {
        if (mType[i] != TYPE_H && mType[i] != TYPE_S)
        {
            restIdx[restCount] = i;
            restDem[restCount] = mDemand[i];
            restTotal += mDemand[i];
            restCount++;
        }
    }
    if (restCount > 0 && waterLeft > 0)
    {
        runPolicyB(restCount, restDem, restTotal, waterLeft, restAlloc);
        for (int k = 0; k < restCount; k++)
        {
            allocC[restIdx[k]] = restAlloc[k];
        }
    }
}

// Computes the four evaluation measures (FULL, ZERO, MIN%, AVG%) for one allocation policy.
// Inputs: n, mDemand, alloc, meas (output array of size 4). Outputs: fills meas[0..3].
void computeMeasures(int n, const long long mDemand[], const long long alloc[], int meas[])
{
    int fullCnt = 0;
    int zeroCnt = 0;
    int minPct = 101;
    long long sumPct = 0;
    for (int i = 0; i < n; i++)
    {
        if (alloc[i] == mDemand[i])
        {
            fullCnt++;
        }
        if (alloc[i] == 0)
        {
            zeroCnt++;
        }
        int pct = (int)((alloc[i] * 100) / mDemand[i]);
        if (pct < minPct)
        {
            minPct = pct;
        }
        sumPct += pct;
    }
    meas[0] = fullCnt;
    meas[1] = zeroCnt;
    meas[2] = minPct;
    meas[3] = (int)(sumPct / n);
}

// Copies all mohalla demands into sortedDem and sorts them in ascending order via selection sort.
// Inputs: n, mDemand, sortedDem (output). Outputs: fills sortedDem[0..n-1] sorted small to large.
void sortDemandsAsc(int n, const long long mDemand[], long long sortedDem[])
{
    for (int i = 0; i < n; i++)
    {
        sortedDem[i] = mDemand[i];
    }
    for (int i = 0; i < n - 1; i++)
    {
        int minIdx = i;
        for (int j = i + 1; j < n; j++)
        {
            if (sortedDem[j] < sortedDem[minIdx])
            {
                minIdx = j;
            }
        }
        long long temp = sortedDem[i];
        sortedDem[i] = sortedDem[minIdx];
        sortedDem[minIdx] = temp;
    }
}

// Counts demands <= x using the exact binary search rule and records comparison count.
// Inputs: n, sortedDem, x, comps (by reference). Outputs: returns answer and sets comps.
int binaryCountLeq(int n, const long long sortedDem[], long long x, int& comps)
{
    int lo = 0;
    int hi = n;
    comps = 0;
    while (lo < hi)
    {
        int mid = (lo + hi) / 2;
        comps++;
        if (sortedDem[mid] <= x)
        {
            lo = mid + 1;
        }
        else
        {
            hi = mid;
        }
    }
    return lo;
}

// Counts demands <= x using the exact linear search rule and records comparison count.
// Inputs: n, sortedDem, x, comps (by reference). Outputs: returns answer and sets comps.
int linearCountLeq(int n, const long long sortedDem[], long long x, int& comps)
{
    int pos = 0;
    comps = 0;
    while (pos < n)
    {
        comps++;
        if (sortedDem[pos] > x)
        {
            break;
        }
        pos++;
    }
    return pos;
}

// Computes the P2 signature from V, Policy A and B allocations/measures, and search results.
// Inputs: n, availWater, allocA/B, measA/B, xVals, ansVals, binComps, linComps. Outputs: returns P2 signature.
long long computeP2Signature(int n, long long availWater, const long long allocA[], const long long allocB[], const int measA[], const int measB[], const long long xVals[], const int ansVals[], const int binComps[], const int linComps[])
{
    long long sig = 0;
    addToSignature(sig, availWater);
    for (int i = 0; i < n; i++)
    {
        addToSignature(sig, allocA[i]);
    }
    for (int i = 0; i < n; i++)
    {
        addToSignature(sig, allocB[i]);
    }
    for (int k = 0; k < 4; k++)
    {
        addToSignature(sig, measA[k]);
    }
    for (int k = 0; k < 4; k++)
    {
        addToSignature(sig, measB[k]);
    }
    for (int q = 0; q < QUERY_COUNT; q++)
    {
        addToSignature(sig, xVals[q]);
        addToSignature(sig, ansVals[q]);
        addToSignature(sig, binComps[q]);
        addToSignature(sig, linComps[q]);
    }
    return sig;
}

// Prints the complete Part 2 (SHARE) report: V, Policy A order, allocation table, measures, searches, and P2 signature.
// Inputs: n, availWater, orderA, demands, allocations, measures, search arrays, p2Sig. Outputs: writes report to cout.
void printPart2(int n, long long availWater, const int orderA[], const long long mDemand[], const long long allocA[], const long long allocB[], const long long allocC[], const int measA[], const int measB[], const int measC[], const long long xVals[], const int ansVals[], const int binComps[], const int linComps[], long long p2Sig)
{
    cout << "--- PART 2: SHARING THE WATER FAIRLY ---" << endl;
    cout << "Available water V = " << availWater << endl;
    cout << "Policy A order:";
    for (int k = 0; k < n; k++)
    {
        cout << " " << (orderA[k] + 1);
    }
    cout << endl;
    cout << setw(4) << "No." << setw(10) << "Demand" << setw(10) << "Policy A" << setw(10) << "Policy B" << setw(10) << "Policy C" << endl;
    for (int i = 0; i < n; i++)
    {
        cout << setw(4) << (i + 1) << setw(10) << mDemand[i] << setw(10) << allocA[i] << setw(10) << allocB[i] << setw(10) << allocC[i] << endl;
    }
    cout << "Measures A: FULL " << measA[0] << ", ZERO " << measA[1] << ", MIN% " << measA[2] << ", AVG% " << measA[3] << endl;
    cout << "Measures B: FULL " << measB[0] << ", ZERO " << measB[1] << ", MIN% " << measB[2] << ", AVG% " << measB[3] << endl;
    cout << "Measures C: FULL " << measC[0] << ", ZERO " << measC[1] << ", MIN% " << measC[2] << ", AVG% " << measC[3] << endl;
    for (int q = 0; q < QUERY_COUNT; q++)
    {
        cout << "X" << (q + 1) << " = " << xVals[q] << ": binary ans=" << ansVals[q] << " (" << binComps[q] << " comps), linear ans=" << ansVals[q] << " (" << linComps[q] << " comps)" << endl;
    }
    cout << "P2 SIGNATURE = " << p2Sig << endl;
}

// Coordinates all Part 2 calculations (Policies A, B, C, measures, searches, signature) and optionally prints report.
// Inputs: n, pct, var, mType, mDemand, totalDemand, showOutput flag. Outputs: returns P2 signature.
long long runPart2(int n, int pct, int var, const int mType[], const long long mDemand[], long long totalDemand, bool showOutput)
{
    long long availWater = (totalDemand * pct) / 100;
    int orderA[MAX_MOHALLAS];
    long long allocA[MAX_MOHALLAS], allocB[MAX_MOHALLAS], allocC[MAX_MOHALLAS], sortedDem[MAX_MOHALLAS];
    int measA[4], measB[4], measC[4];
    runPolicyA(n, var, mType, mDemand, availWater, orderA, allocA);
    runPolicyB(n, mDemand, totalDemand, availWater, allocB);
    runPolicyC(n, mType, mDemand, availWater, allocC);
    computeMeasures(n, mDemand, allocA, measA);
    computeMeasures(n, mDemand, allocB, measB);
    computeMeasures(n, mDemand, allocC, measC);
    sortDemandsAsc(n, mDemand, sortedDem);
    long long xVals[QUERY_COUNT] = {availWater / n, SEARCH_X2, SEARCH_X3};
    int ansVals[QUERY_COUNT], binComps[QUERY_COUNT], linComps[QUERY_COUNT];
    for (int q = 0; q < QUERY_COUNT; q++)
    {
        ansVals[q] = binaryCountLeq(n, sortedDem, xVals[q], binComps[q]);
        linearCountLeq(n, sortedDem, xVals[q], linComps[q]);
    }
    long long p2Sig = computeP2Signature(n, availWater, allocA, allocB, measA, measB, xVals, ansVals, binComps, linComps);
    if (showOutput)
    {
        printPart2(n, availWater, orderA, mDemand, allocA, allocB, allocC, measA, measB, measC, xVals, ansVals, binComps, linComps, p2Sig);
    }
    return p2Sig;
}

// Generates M emergency tanker requests using startPart(state, id, 3) in exact draw order.
// Inputs: id, m, reqSize (output), reqPrio (output). Outputs: fills reqSize[0..m-1] and reqPrio[0..m-1].
void generateRequests(long long id, int m, long long reqSize[], int reqPrio[])
{
    long long state = 0;
    startPart(state, id, 3);
    for (int j = 0; j < m; j++)
    {
        reqSize[j] = rnd(state, 10, 90) * 100;
        reqPrio[j] = (int)rnd(state, 1, 9);
    }
}

// Checks whether a candidate group strictly improves on the best group (higher priority, or equal priority and fewer litres).
// Inputs: curPrio, curLitres, bestPrio, bestLitres. Outputs: returns true only if strictly better.
bool isBetterGroup(int curPrio, long long curLitres, int bestPrio, long long bestLitres)
{
    if (curPrio != bestPrio)
    {
        return curPrio > bestPrio;
    }
    return curLitres < bestLitres;
}

// Recursively tries TAKE then SKIP for each request (Versions 1, 2, 3) and updates the best feasible group.
// Inputs: idx, m, capQ, request/suffix arrays, version, current state, best state (by ref), callCount (by ref). Outputs: updates best and callCount.
void searchTankerRec(int idx, int m, long long capQ, const long long reqSize[], const int reqPrio[], const int suffixPrio[], int version, int curPrio, long long curLitres, int curTaken[], int& bestPrio, long long& bestLitres, int bestTaken[], long long& callCount)
{
    callCount++;
    // Version 3 prunes only on strict '<' so ties in priority with fewer litres are never pruned.
    if (version == 3 && curPrio + suffixPrio[idx] < bestPrio)
    {
        return;
    }
    if (idx == m)
    {
        if (curLitres <= capQ && isBetterGroup(curPrio, curLitres, bestPrio, bestLitres))
        {
            bestPrio = curPrio;
            bestLitres = curLitres;
            for (int i = 0; i < m; i++)
            {
                bestTaken[i] = curTaken[i];
            }
        }
        return;
    }
    if (version == 1 || curLitres + reqSize[idx] <= capQ)
    {
        curTaken[idx] = 1;
        searchTankerRec(idx + 1, m, capQ, reqSize, reqPrio, suffixPrio, version, curPrio + reqPrio[idx], curLitres + reqSize[idx], curTaken, bestPrio, bestLitres, bestTaken, callCount);
    }
    curTaken[idx] = 0;
    searchTankerRec(idx + 1, m, capQ, reqSize, reqPrio, suffixPrio, version, curPrio, curLitres, curTaken, bestPrio, bestLitres, bestTaken, callCount);
}

// Prepares suffix priority sums and runs one version (1, 2, or 3) of the recursive tanker search.
// Inputs: m, capQ, reqSize, reqPrio, version, best outputs (by ref), callCount (by ref). Outputs: updates best and callCount.
void solveTankerVersion(int m, long long capQ, const long long reqSize[], const int reqPrio[], int version, int& bestPrio, long long& bestLitres, int bestTaken[], long long& callCount)
{
    int suffixPrio[MAX_REQUESTS + 1];
    int curTaken[MAX_REQUESTS];
    suffixPrio[m] = 0;
    for (int i = m - 1; i >= 0; i--)
    {
        suffixPrio[i] = reqPrio[i] + suffixPrio[i + 1];
        curTaken[i] = 0;
        bestTaken[i] = 0;
    }
    bestPrio = 0;
    bestLitres = 0;
    callCount = 0;
    searchTankerRec(0, m, capQ, reqSize, reqPrio, suffixPrio, version, 0, 0, curTaken, bestPrio, bestLitres, bestTaken, callCount);
}

// Checks whether two binary selection arrays choose the exact same requests.
// Inputs: m, a, b (0/1 arrays). Outputs: returns true if identical on 0..m-1.
bool groupsMatch(int m, const int a[], const int b[])
{
    for (int i = 0; i < m; i++)
    {
        if (a[i] != b[i])
        {
            return false;
        }
    }
    return true;
}

// Computes the P3 signature from requests, best group, call counts, and the 4-request small test.
// Inputs: m, requests, best group/stats, calls[3], q4, small group/stats/calls. Outputs: returns P3 signature.
long long computeP3Signature(int m, const long long reqSize[], const int reqPrio[], const int bestTaken[], int bestPrio, long long bestLitres, const long long calls[], long long q4, const int smallTaken[], int smallPrio, long long smallLitres, long long smallCalls)
{
    long long sig = 0;
    for (int j = 0; j < m; j++)
    {
        addToSignature(sig, reqSize[j]);
        addToSignature(sig, reqPrio[j]);
    }
    for (int j = 0; j < m; j++)
    {
        if (bestTaken[j] == 1)
        {
            addToSignature(sig, j + 1);
        }
    }
    addToSignature(sig, bestPrio);
    addToSignature(sig, bestLitres);
    for (int v = 0; v < 3; v++)
    {
        addToSignature(sig, calls[v]);
    }
    addToSignature(sig, q4);
    for (int j = 0; j < 4; j++)
    {
        if (smallTaken[j] == 1)
        {
            addToSignature(sig, j + 1);
        }
    }
    addToSignature(sig, smallPrio);
    addToSignature(sig, smallLitres);
    addToSignature(sig, smallCalls);
    return sig;
}

// Prints the complete Part 3 (TANKER) report: requests, best group, call counts, consistency check, small test, and P3 signature.
// Inputs: m, capQ, requests, best group/stats, calls[3], allSame, small test stats, p3Sig. Outputs: writes Part 3 report to cout.
void printPart3(int m, long long capQ, const long long reqSize[], const int reqPrio[], const int bestTaken[], int bestPrio, long long bestLitres, const long long calls[], bool allSame, long long q4, const int smallTaken[], int smallPrio, long long smallLitres, long long smallCalls, long long p3Sig)
{
    cout << "--- PART 3: THE EMERGENCY TANKER ---" << endl;
    cout << "Tanker capacity Q = " << capQ << " litres, M = " << m << " requests" << endl;
    for (int j = 0; j < m; j++)
    {
        cout << "Request " << setw(2) << (j + 1) << ": " << setw(4) << reqSize[j] << " litres, priority " << reqPrio[j] << endl;
    }
    cout << "Best group:";
    for (int j = 0; j < m; j++)
    {
        if (bestTaken[j] == 1)
        {
            cout << " " << (j + 1);
        }
    }
    cout << " (" << bestLitres << " litres, priority " << bestPrio << ")" << endl;
    cout << "Calls: Version 1 = " << calls[0] << ", Version 2 = " << calls[1] << ", Version 3 = " << calls[2] << endl;
    cout << "SAME ANSWER IN ALL VERSIONS: " << (allSame ? "YES" : "NO") << endl;
    cout << "Small test (Q4 = " << q4 << "): best group";
    for (int j = 0; j < 4; j++)
    {
        if (smallTaken[j] == 1)
        {
            cout << " " << (j + 1);
        }
    }
    cout << " (" << smallLitres << " litres, priority " << smallPrio << "), " << smallCalls << " calls" << endl;
    cout << "P3 SIGNATURE = " << p3Sig << endl;
}

// Generates requests, runs all three recursive search versions plus the 4-request small test, and optionally prints Part 3.
// Inputs: id, m, capQ, showOutput flag. Outputs: returns P3 signature.
long long runPart3(long long id, int m, long long capQ, bool showOutput)
{
    long long reqSize[MAX_REQUESTS], calls[3], bestLitres[3];
    int reqPrio[MAX_REQUESTS], bestPrio[3], bestTaken[3][MAX_REQUESTS];
    generateRequests(id, m, reqSize, reqPrio);
    for (int v = 0; v < 3; v++)
    {
        solveTankerVersion(m, capQ, reqSize, reqPrio, v + 1, bestPrio[v], bestLitres[v], bestTaken[v], calls[v]);
    }
    bool allSame = (bestPrio[0] == bestPrio[1] && bestPrio[1] == bestPrio[2] && bestLitres[0] == bestLitres[1] && bestLitres[1] == bestLitres[2] && groupsMatch(m, bestTaken[0], bestTaken[1]) && groupsMatch(m, bestTaken[1], bestTaken[2]));
    long long q4 = (reqSize[0] + reqSize[1] + reqSize[2] + reqSize[3]) / 2;
    int smallTaken[MAX_REQUESTS], smallPrio = 0;
    long long smallLitres = 0, smallCalls = 0;
    solveTankerVersion(4, q4, reqSize, reqPrio, 2, smallPrio, smallLitres, smallTaken, smallCalls);
    long long p3Sig = computeP3Signature(m, reqSize, reqPrio, bestTaken[0], bestPrio[0], bestLitres[0], calls, q4, smallTaken, smallPrio, smallLitres, smallCalls);
    if (showOutput)
    {
        printPart3(m, capQ, reqSize, reqPrio, bestTaken[0], bestPrio[0], bestLitres[0], calls, allSame, q4, smallTaken, smallPrio, smallLitres, smallCalls, p3Sig);
    }
    return p3Sig;
}

// Prints the opening banner and launches the Part 6 control room command loop.
// Inputs: interactive or redirected commands from stdin. Outputs: returns 0 on completion.
int main()
{
    printHeader();
    runControlRoom();
    return 0;
}

// Returns the non-negative magnitude of an integer without using cstdlib or cmath.
// Inputs: x (integer). Outputs: returns |x|.
int myAbs(int x)
{
    return (x < 0) ? -x : x;
}

// Smooths the height grid smRounds times using old values from all in-bounds 4-neighbours plus self.
// Inputs: rows, cols, smRounds, h (grid updated in place). Outputs: updates h after all smoothing rounds.
void smoothHeightMap(int rows, int cols, int smRounds, int h[][MAX_GRID])
{
    int tempH[MAX_GRID][MAX_GRID];
    for (int round = 0; round < smRounds; round++)
    {
        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < cols; j++)
            {
                int sum = h[i][j];
                int cnt = 1;
                if (i > 0) { sum += h[i - 1][j]; cnt++; }
                if (j + 1 < cols) { sum += h[i][j + 1]; cnt++; }
                if (i + 1 < rows) { sum += h[i + 1][j]; cnt++; }
                if (j > 0) { sum += h[i][j - 1]; cnt++; }
                tempH[i][j] = sum / cnt;
            }
        }
        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < cols; j++)
            {
                h[i][j] = tempH[i][j];
            }
        }
    }
}

// Places count wells or rocks on empty cells, redrawing (r, c) if occupied by a well or rock.
// Inputs: state (by ref), rows, cols, count, kind, cellKind grid. Outputs: marks cells in cellKind.
void placeFeatures(long long& state, int rows, int cols, int count, int kind, int cellKind[][MAX_GRID])
{
    for (int k = 0; k < count; k++)
    {
        int r = 0;
        int c = 0;
        do
        {
            r = (int)rnd(state, 0, rows - 1);
            c = (int)rnd(state, 0, cols - 1);
        }
        while (cellKind[r][c] != CELL_NORMAL);
        cellKind[r][c] = kind;
    }
}

// Builds the Part 4 height map, wells, rocks, and storm rainfall in exact RNG draw order.
// Inputs: id, map dimensions/counts, output grids h, cellKind, rain. Outputs: fills h, cellKind, and rain.
void buildValleyMap(long long id, int rows, int cols, int smRounds, int kw, int kb, int h[][MAX_GRID], int cellKind[][MAX_GRID], int rain[][MAX_GRID])
{
    long long state = 0;
    startPart(state, id, 4);
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            h[i][j] = (int)rnd(state, 0, 499);
            cellKind[i][j] = CELL_NORMAL;
        }
    }
    smoothHeightMap(rows, cols, smRounds, h);
    int cr = (int)rnd(state, 0, rows - 1);
    int cc = (int)rnd(state, 0, cols - 1);
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            h[i][j] += 12 * (myAbs(i - cr) + myAbs(j - cc));
        }
    }
    placeFeatures(state, rows, cols, kw, CELL_WELL, cellKind);
    placeFeatures(state, rows, cols, kb, CELL_ROCK, cellKind);
    int sr = (int)rnd(state, 0, rows - 1);
    int sc = (int)rnd(state, 0, cols - 1);
    int stormP = (int)rnd(state, 60, 120);
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            int mm = stormP - 6 * (myAbs(i - sr) + myAbs(j - sc));
            rain[i][j] = (mm < 0 || cellKind[i][j] == CELL_ROCK) ? 0 : mm;
        }
    }
}

// Fills the 4-direction step offsets (dr, dc) and arrow symbols in priority order for DIR (0..7).
// Inputs: dirOrder (0..7), output arrays dr[4], dc[4], sym[4]. Outputs: populates direction sequence.
void getDirPattern(int dirOrder, int dr[], int dc[], char sym[])
{
    const int baseDr[4] = {-1, 0, 1, 0};
    const int baseDc[4] = {0, 1, 0, -1};
    const char baseSym[4] = {'^', '>', 'v', '<'};
    const int seq[8][4] = {
        {0, 1, 2, 3}, {1, 2, 3, 0}, {2, 3, 0, 1}, {3, 0, 1, 2},
        {0, 3, 2, 1}, {3, 2, 1, 0}, {2, 1, 0, 3}, {1, 0, 3, 2}
    };
    for (int k = 0; k < 4; k++)
    {
        int d = seq[dirOrder][k];
        dr[k] = baseDr[d];
        dc[k] = baseDc[d];
        sym[k] = baseSym[d];
    }
}

// Determines whether cell (r, c) flows to a strictly lower non-rock neighbour or acts as a sink/well/rock.
// Inputs: r, c, dimensions, dirOrder, h, cellKind, nextR/nextC/flowSym (by ref). Outputs: returns true if water flows.
bool nextFlowStep(int r, int c, int rows, int cols, int dirOrder, const int h[][MAX_GRID], const int cellKind[][MAX_GRID], int& nextR, int& nextC, char& flowSym)
{
    if (cellKind[r][c] == CELL_ROCK) { flowSym = '#'; return false; }
    if (cellKind[r][c] == CELL_WELL) { flowSym = 'W'; return false; }
    int dr[4], dc[4];
    char sym[4];
    getDirPattern(dirOrder, dr, dc, sym);
    int bestH = h[r][c];
    bool flows = false;
    flowSym = 'o';
    for (int k = 0; k < 4; k++)
    {
        int nr = r + dr[k];
        int nc = c + dc[k];
        if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && cellKind[nr][nc] != CELL_ROCK)
        {
            if (h[nr][nc] < bestH)
            {
                bestH = h[nr][nc];
                nextR = nr;
                nextC = nc;
                flowSym = sym[k];
                flows = true;
            }
        }
    }
    return flows;
}

// Recursively traces downhill from (r, c) using saved sink memoization arrays initialized to -1.
// Inputs: r, c, grid dimensions, dirOrder, h, cellKind, memoR/memoC, sinkR/sinkC/calls (by ref). Outputs: sets sink coords and counts calls.
void findSinkMemo(int r, int c, int rows, int cols, int dirOrder, const int h[][MAX_GRID], const int cellKind[][MAX_GRID], int memoR[][MAX_GRID], int memoC[][MAX_GRID], int& sinkR, int& sinkC, long long& calls)
{
    calls++;
    if (memoR[r][c] != -1)
    {
        sinkR = memoR[r][c];
        sinkC = memoC[r][c];
        return;
    }
    int nr = -1, nc = -1;
    char unusedSym = 'o';
    if (!nextFlowStep(r, c, rows, cols, dirOrder, h, cellKind, nr, nc, unusedSym))
    {
        sinkR = r;
        sinkC = c;
    }
    else
    {
        findSinkMemo(nr, nc, rows, cols, dirOrder, h, cellKind, memoR, memoC, sinkR, sinkC, calls);
    }
    memoR[r][c] = sinkR;
    memoC[r][c] = sinkC;
}

// Recursively traces downhill from (r, c) without memoization and counts every call.
// Inputs: r, c, grid dimensions, dirOrder, h, cellKind, sinkR/sinkC/calls (by ref). Outputs: sets sink coords and counts calls.
void findSinkNoMemo(int r, int c, int rows, int cols, int dirOrder, const int h[][MAX_GRID], const int cellKind[][MAX_GRID], int& sinkR, int& sinkC, long long& calls)
{
    calls++;
    int nr = -1, nc = -1;
    char unusedSym = 'o';
    if (!nextFlowStep(r, c, rows, cols, dirOrder, h, cellKind, nr, nc, unusedSym))
    {
        sinkR = r;
        sinkC = c;
        return;
    }
    findSinkNoMemo(nr, nc, rows, cols, dirOrder, h, cellKind, sinkR, sinkC, calls);
}

// Maps 0-based sorted basin index to its single-character name ('A'..'Z', then 'a'..'z').
// Inputs: index (>= 0). Outputs: returns basin name char ('?' if index >= 52).
char basinLabel(int index)
{
    if (index < 26)
    {
        return (char)('A' + index);
    }
    if (index < 52)
    {
        return (char)('a' + (index - 26));
    }
    return '?';
}

// Sorts basins by sink height ascending, breaking ties by smaller sink row then smaller sink column.
// Inputs: basinCount and parallel basin arrays. Outputs: sorts all basin arrays in place.
void sortBasins(int basinCount, int basinR[], int basinC[], int basinHeight[], int basinIsWell[], int basinCells[], long long basinWater[])
{
    for (int i = 0; i < basinCount - 1; i++)
    {
        int best = i;
        for (int j = i + 1; j < basinCount; j++)
        {
            if (basinHeight[j] < basinHeight[best]
                || (basinHeight[j] == basinHeight[best] && basinR[j] < basinR[best])
                || (basinHeight[j] == basinHeight[best] && basinR[j] == basinR[best] && basinC[j] < basinC[best]))
            {
                best = j;
            }
        }
        if (best != i)
        {
            int tInt = basinR[i]; basinR[i] = basinR[best]; basinR[best] = tInt;
            tInt = basinC[i]; basinC[i] = basinC[best]; basinC[best] = tInt;
            tInt = basinHeight[i]; basinHeight[i] = basinHeight[best]; basinHeight[best] = tInt;
            tInt = basinIsWell[i]; basinIsWell[i] = basinIsWell[best]; basinIsWell[best] = tInt;
            tInt = basinCells[i]; basinCells[i] = basinCells[best]; basinCells[best] = tInt;
            long long tLL = basinWater[i]; basinWater[i] = basinWater[best]; basinWater[best] = tLL;
        }
    }
}

// Adds cell (r, c) and its rain contribution (200 L per mm) to its sink's basin record.
// Inputs: cell (r, c), sink (sr, sc), h, cellKind, rain, basin arrays & count (by ref). Outputs: updates basin lists.
void addCellToBasin(int r, int c, int sr, int sc, const int h[][MAX_GRID], const int cellKind[][MAX_GRID], const int rain[][MAX_GRID], int& basinCount, int basinR[], int basinC[], int basinHeight[], int basinIsWell[], int basinCells[], long long basinWater[])
{
    int idx = -1;
    for (int b = 0; b < basinCount; b++)
    {
        if (basinR[b] == sr && basinC[b] == sc)
        {
            idx = b;
            break;
        }
    }
    if (idx == -1)
    {
        idx = basinCount;
        basinCount++;
        basinR[idx] = sr;
        basinC[idx] = sc;
        basinHeight[idx] = h[sr][sc];
        basinIsWell[idx] = (cellKind[sr][sc] == CELL_WELL) ? 1 : 0;
        basinCells[idx] = 0;
        basinWater[idx] = 0;
    }
    basinCells[idx]++;
    basinWater[idx] += (long long)rain[r][c] * RAIN_LITRES_PER_MM;
}

// Runs both recursive sink-finders over every non-rock cell, builds flowMap, and aggregates basins.
// Inputs: grid info, h, cellKind, rain, output maps/basin arrays, call counters. Outputs: fills flows, cellSinks, basins, calls.
void computeFlowsAndSinks(int rows, int cols, int dirOrder, const int h[][MAX_GRID], const int cellKind[][MAX_GRID], const int rain[][MAX_GRID], char flowMap[][MAX_GRID], int cellSinkR[][MAX_GRID], int cellSinkC[][MAX_GRID], int& basinCount, int basinR[], int basinC[], int basinHeight[], int basinIsWell[], int basinCells[], long long basinWater[], long long& callsMemo, long long& callsNoMemo)
{
    int memoR[MAX_GRID][MAX_GRID], memoC[MAX_GRID][MAX_GRID];
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++) { memoR[i][j] = -1; memoC[i][j] = -1; }
    }
    basinCount = 0; callsMemo = 0; callsNoMemo = 0;
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            int nr = -1, nc = -1;
            nextFlowStep(i, j, rows, cols, dirOrder, h, cellKind, nr, nc, flowMap[i][j]);
            if (cellKind[i][j] == CELL_ROCK) { cellSinkR[i][j] = -1; cellSinkC[i][j] = -1; continue; }
            int sr = -1, sc = -1, sr2 = -1, sc2 = -1;
            findSinkMemo(i, j, rows, cols, dirOrder, h, cellKind, memoR, memoC, sr, sc, callsMemo);
            findSinkNoMemo(i, j, rows, cols, dirOrder, h, cellKind, sr2, sc2, callsNoMemo);
            cellSinkR[i][j] = sr; cellSinkC[i][j] = sc;
            addCellToBasin(i, j, sr, sc, h, cellKind, rain, basinCount, basinR, basinC, basinHeight, basinIsWell, basinCells, basinWater);
        }
    }
}

// Assigns sorted basin letters ('A'..'Z', 'a'..'z', '#' for rocks) to every cell in basinMap.
// Inputs: rows, cols, cellKind, cellSink coords, sorted basin coords/count, basinMap (output). Outputs: fills basinMap.
void fillBasinMap(int rows, int cols, const int cellKind[][MAX_GRID], const int cellSinkR[][MAX_GRID], const int cellSinkC[][MAX_GRID], int basinCount, const int basinR[], const int basinC[], char basinMap[][MAX_GRID])
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (cellKind[i][j] == CELL_ROCK)
            {
                basinMap[i][j] = '#';
                continue;
            }
            basinMap[i][j] = '?';
            for (int b = 0; b < basinCount; b++)
            {
                if (cellSinkR[i][j] == basinR[b] && cellSinkC[i][j] == basinC[b])
                {
                    basinMap[i][j] = basinLabel(b);
                    break;
                }
            }
        }
    }
}

// Computes the P4 signature from heights, basin letters, sorted basin table, and recursive call counts.
// Inputs: dimensions, h, basinMap, basin table arrays, callsMemo, callsNoMemo. Outputs: returns P4 signature.
long long computeP4Signature(int rows, int cols, const int h[][MAX_GRID], const char basinMap[][MAX_GRID], int basinCount, const int basinR[], const int basinC[], const int basinCells[], const long long basinWater[], long long callsMemo, long long callsNoMemo)
{
    long long sig = 0;
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++) { addToSignature(sig, h[i][j]); }
    }
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++) { addToSignature(sig, (long long)basinMap[i][j]); }
    }
    for (int b = 0; b < basinCount; b++)
    {
        addToSignature(sig, basinR[b]);
        addToSignature(sig, basinC[b]);
        addToSignature(sig, basinCells[b]);
        addToSignature(sig, basinWater[b]);
    }
    addToSignature(sig, callsMemo);
    addToSignature(sig, callsNoMemo);
    return sig;
}

// Prints the height map (optional for TESTMAP), flow map, and basin map.
// Inputs: rows, cols, h, flowMap, basinMap, showHeights flag. Outputs: writes maps to cout.
void printPart4Maps(int rows, int cols, const int h[][MAX_GRID], const char flowMap[][MAX_GRID], const char basinMap[][MAX_GRID], bool showHeights)
{
    if (showHeights)
    {
        cout << "Height map:" << endl;
        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < cols; j++) { cout << setw(4) << h[i][j]; }
            cout << endl;
        }
    }
    cout << "Flow map:" << endl;
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++) { cout << flowMap[i][j] << (j + 1 < cols ? " " : ""); }
        cout << endl;
    }
    cout << "Basin map:" << endl;
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++) { cout << basinMap[i][j] << (j + 1 < cols ? " " : ""); }
        cout << endl;
    }
}

// Prints the sorted basin summary table, recursive call counts, and optional P4 signature.
// Inputs: basin table arrays/count, call counts, p4Sig, showSig flag. Outputs: writes summary to cout.
void printPart4Summary(int basinCount, const int basinR[], const int basinC[], const int basinHeight[], const int basinIsWell[], const int basinCells[], const long long basinWater[], long long callsMemo, long long callsNoMemo, long long p4Sig, bool showSig)
{
    cout << "Basins (" << basinCount << "):" << endl;
    cout << setw(6) << "Basin" << setw(11) << "Sink" << setw(8) << "Height" << setw(9) << "Type" << setw(7) << "Cells" << setw(12) << "Water(L)" << endl;
    for (int b = 0; b < basinCount; b++)
    {
        cout << setw(6) << basinLabel(b) << "  (" << setw(2) << basinR[b] << "," << setw(2) << basinC[b] << ")"
             << setw(8) << basinHeight[b] << setw(9) << (basinIsWell[b] == 1 ? "WELL" : "NATURAL")
             << setw(7) << basinCells[b] << setw(12) << basinWater[b] << endl;
    }
    cout << "Calls: with memory = " << callsMemo << ", without memory = " << callsNoMemo << endl;
    if (showSig) { cout << "P4 SIGNATURE = " << p4Sig << endl; }
}

// Runs Part 4 (MAP): builds valley grid, computes flows/basins/calls/signature, and optionally prints report.
// Inputs: id, map dimensions, smoothing rounds, dirOrder, well/rock counts, showOutput flag. Outputs: returns P4 signature.
long long runPart4(long long id, int rows, int cols, int smRounds, int dirOrder, int kw, int kb, bool showOutput)
{
    int h[MAX_GRID][MAX_GRID], cellKind[MAX_GRID][MAX_GRID], rain[MAX_GRID][MAX_GRID];
    int cellSinkR[MAX_GRID][MAX_GRID], cellSinkC[MAX_GRID][MAX_GRID];
    char flowMap[MAX_GRID][MAX_GRID], basinMap[MAX_GRID][MAX_GRID];
    int basinCount = 0, basinR[MAX_BASINS], basinC[MAX_BASINS], basinHeight[MAX_BASINS], basinIsWell[MAX_BASINS], basinCells[MAX_BASINS];
    long long basinWater[MAX_BASINS], callsMemo = 0, callsNoMemo = 0;
    buildValleyMap(id, rows, cols, smRounds, kw, kb, h, cellKind, rain);
    computeFlowsAndSinks(rows, cols, dirOrder, h, cellKind, rain, flowMap, cellSinkR, cellSinkC, basinCount, basinR, basinC, basinHeight, basinIsWell, basinCells, basinWater, callsMemo, callsNoMemo);
    sortBasins(basinCount, basinR, basinC, basinHeight, basinIsWell, basinCells, basinWater);
    fillBasinMap(rows, cols, cellKind, cellSinkR, cellSinkC, basinCount, basinR, basinC, basinMap);
    long long p4Sig = computeP4Signature(rows, cols, h, basinMap, basinCount, basinR, basinC, basinCells, basinWater, callsMemo, callsNoMemo);
    if (showOutput)
    {
        cout << "--- PART 4: MAP THE VALLEY ---" << endl;
        printPart4Maps(rows, cols, h, flowMap, basinMap, true);
        printPart4Summary(basinCount, basinR, basinC, basinHeight, basinIsWell, basinCells, basinWater, callsMemo, callsNoMemo, p4Sig, true);
    }
    return p4Sig;
}

// Extracts sorted pipes (AB, AC, ..., BC, ...) and degree counts from the adjacency matrix.
// Inputs: nr, adj matrix, output pipeU/pipeV/deg arrays, numPipes (by ref). Outputs: fills lists and counts.
void extractPipeList(int nr, const int adj[][MAX_RES], int pipeU[], int pipeV[], int deg[], int& numPipes)
{
    numPipes = 0;
    for (int i = 0; i < nr; i++)
    {
        deg[i] = 0;
    }
    for (int u = 0; u < nr; u++)
    {
        for (int v = u + 1; v < nr; v++)
        {
            if (adj[u][v] == 1)
            {
                pipeU[numPipes] = u;
                pipeV[numPipes] = v;
                numPipes++;
                deg[u]++;
                deg[v]++;
            }
        }
    }
}

// Builds the Part 5 reservoir pipe network in exact RNG order using startPart(state, id, 5).
// Inputs: id, nr, output adj matrix, pipeU/pipeV/deg, numPipes (by ref). Outputs: fills network and sorted pipe list.
void buildPipeNetwork(long long id, int nr, int adj[][MAX_RES], int pipeU[], int pipeV[], int deg[], int& numPipes)
{
    long long state = 0;
    startPart(state, id, 5);
    for (int i = 0; i < nr; i++)
    {
        for (int j = 0; j < nr; j++) { adj[i][j] = 0; }
    }
    for (int u = 0; u < nr; u++)
    {
        for (int v = u + 1; v < nr; v++)
        {
            if (rnd(state, 1, 100) <= 40)
            {
                adj[u][v] = 1;
                adj[v][u] = 1;
            }
        }
    }
    for (int v = 1; v < nr; v++)
    {
        bool hasPrev = false;
        for (int u = 0; u < v; u++)
        {
            if (adj[u][v] == 1) { hasPrev = true; break; }
        }
        if (!hasPrev) { adj[v - 1][v] = 1; adj[v][v - 1] = 1; }
    }
    extractPipeList(nr, adj, pipeU, pipeV, deg, numPipes);
}

// Copies an nr x nr long long matrix src into dst.
// Inputs: nr, src, dst (output). Outputs: updates dst.
void copyMatrixMod(int nr, const long long src[][MAX_RES], long long dst[][MAX_RES])
{
    for (int i = 0; i < nr; i++)
    {
        for (int j = 0; j < nr; j++) { dst[i][j] = src[i][j]; }
    }
}

// Multiplies two nr x nr matrices modulo 1000003 and increments the multiplication counter.
// Inputs: nr, x, y, out (safe if aliasing x or y), multCount (by ref). Outputs: writes (x * y) % 1000003 to out.
void matMultMod(int nr, const long long x[][MAX_RES], const long long y[][MAX_RES], long long out[][MAX_RES], long long& multCount)
{
    long long tmp[MAX_RES][MAX_RES];
    for (int i = 0; i < nr; i++)
    {
        for (int j = 0; j < nr; j++)
        {
            long long sum = 0;
            for (int k = 0; k < nr; k++)
            {
                sum = (sum + (x[i][k] * y[k][j]) % WALK_MOD) % WALK_MOD;
            }
            tmp[i][j] = sum;
        }
    }
    copyMatrixMod(nr, tmp, out);
    multCount++;
}

// Computes A^kWalk modulo 1000003 by repeated multiplication and counts multiplications.
// Inputs: nr, baseA, kWalk (>= 1), wOut (output), multCount (by ref). Outputs: fills wOut and multCount.
void matPowRepeated(int nr, const long long baseA[][MAX_RES], int kWalk, long long wOut[][MAX_RES], long long& multCount)
{
    multCount = 0;
    copyMatrixMod(nr, baseA, wOut);
    for (int step = 1; step < kWalk; step++)
    {
        matMultMod(nr, wOut, baseA, wOut, multCount);
    }
}

// Recursively computes A^kWalk modulo 1000003 via binary exponentiation and counts multiplications.
// Inputs: nr, baseA, kWalk (>= 1), wOut (output), multCount (by ref). Outputs: fills wOut and updates multCount.
void matPowRec(int nr, const long long baseA[][MAX_RES], int kWalk, long long wOut[][MAX_RES], long long& multCount)
{
    if (kWalk == 1)
    {
        copyMatrixMod(nr, baseA, wOut);
        return;
    }
    long long halfMat[MAX_RES][MAX_RES];
    matPowRec(nr, baseA, kWalk / 2, halfMat, multCount);
    matMultMod(nr, halfMat, halfMat, wOut, multCount);
    if (kWalk % 2 == 1)
    {
        matMultMod(nr, wOut, baseA, wOut, multCount);
    }
}

// Checks whether two nr x nr long long matrices are identical in every entry.
// Inputs: nr, x, y. Outputs: returns true if x[i][j] == y[i][j] for all entries.
bool matricesEqual(int nr, const long long x[][MAX_RES], const long long y[][MAX_RES])
{
    for (int i = 0; i < nr; i++)
    {
        for (int j = 0; j < nr; j++)
        {
            if (x[i][j] != y[i][j]) { return false; }
        }
    }
    return true;
}

// Recursively computes the determinant of an s x s matrix by expanding along row 0 for every column.
// Inputs: s (>= 1), m matrix, detCalls (by ref). Outputs: returns determinant and counts every call.
long long detRec(int s, const long long m[][MAX_RES], long long& detCalls)
{
    detCalls++;
    if (s == 1) { return m[0][0]; }
    long long total = 0;
    long long sign = 1;
    for (int col = 0; col < s; col++)
    {
        long long minorMat[MAX_RES][MAX_RES];
        for (int r = 1; r < s; r++)
        {
            int dstCol = 0;
            for (int c = 0; c < s; c++)
            {
                if (c != col) { minorMat[r - 1][dstCol] = m[r][c]; dstCol++; }
            }
        }
        total += sign * m[0][col] * detRec(s - 1, minorMat, detCalls);
        sign = -sign;
    }
    return total;
}

// Builds the Laplacian matrix L without its last row/column and returns the spanning-tree plan count.
// Inputs: nr, adj matrix, deg array, detCalls (by ref). Outputs: returns Kirchhoff plan count and sets detCalls.
long long countPlansKirchhoff(int nr, const int adj[][MAX_RES], const int deg[], long long& detCalls)
{
    detCalls = 0;
    if (nr <= 1) { return 1; }
    long long lap[MAX_RES][MAX_RES];
    int subSize = nr - 1;
    for (int i = 0; i < subSize; i++)
    {
        for (int j = 0; j < subSize; j++)
        {
            if (i == j) { lap[i][j] = deg[i]; }
            else { lap[i][j] = (adj[i][j] == 1) ? -1 : 0; }
        }
    }
    return detRec(subSize, lap, detCalls);
}

// Recursively visits all reservoirs reachable from u using only edges currently active in subAdj.
// Inputs: u, nr, subAdj, visited array. Outputs: marks reachable reservoirs in visited.
void dfsVisitRes(int u, int nr, const int subAdj[][MAX_RES], int visited[])
{
    visited[u] = 1;
    for (int v = 0; v < nr; v++)
    {
        if (subAdj[u][v] == 1 && visited[v] == 0)
        {
            dfsVisitRes(v, nr, subAdj, visited);
        }
    }
}

// Recursively chooses combinations of (nr - 1) pipes in increasing order and counts spanning trees via DFS.
// Inputs: pipeIdx, chosenCount, nr, numPipes, pipe lists, subAdj, groupsChecked/plansFound (by ref). Outputs: updates counters.
void tryPipeGroupsRec(int pipeIdx, int chosenCount, int nr, int numPipes, const int pipeU[], const int pipeV[], int subAdj[][MAX_RES], long long& groupsChecked, long long& plansFound)
{
    int need = (nr - 1) - chosenCount;
    if (need == 0)
    {
        groupsChecked++;
        int visited[MAX_RES];
        for (int i = 0; i < nr; i++) { visited[i] = 0; }
        dfsVisitRes(0, nr, subAdj, visited);
        for (int i = 0; i < nr; i++)
        {
            if (visited[i] == 0) { return; }
        }
        plansFound++;
        return;
    }
    for (int i = pipeIdx; i <= numPipes - need; i++)
    {
        int u = pipeU[i], v = pipeV[i];
        subAdj[u][v] = 1; subAdj[v][u] = 1;
        tryPipeGroupsRec(i + 1, chosenCount + 1, nr, numPipes, pipeU, pipeV, subAdj, groupsChecked, plansFound);
        subAdj[u][v] = 0; subAdj[v][u] = 0;
    }
}

// Coordinates Method 2: tests every group of (nr - 1) pipes for full connectivity from reservoir A.
// Inputs: nr, numPipes, pipeU, pipeV, groupsChecked (by ref). Outputs: returns plansFound and sets groupsChecked.
long long countPlansByGroups(int nr, int numPipes, const int pipeU[], const int pipeV[], long long& groupsChecked)
{
    int subAdj[MAX_RES][MAX_RES];
    for (int i = 0; i < nr; i++)
    {
        for (int j = 0; j < nr; j++) { subAdj[i][j] = 0; }
    }
    groupsChecked = 0;
    long long plansFound = 0;
    tryPipeGroupsRec(0, 0, nr, numPipes, pipeU, pipeV, subAdj, groupsChecked, plansFound);
    return plansFound;
}

// Computes the P5 signature from NR, pipe count/endpoints, W entries, multiplications, and plan counts.
// Inputs: nr, pipe list, wMat, mult1/2, plansDet, detCalls, groupsChecked, plansGroups. Outputs: returns P5 signature.
long long computeP5Signature(int nr, int numPipes, const int pipeU[], const int pipeV[], const long long wMat[][MAX_RES], long long mult1, long long mult2, long long plansDet, long long detCalls, long long groupsChecked, long long plansGroups)
{
    long long sig = 0;
    addToSignature(sig, nr);
    addToSignature(sig, numPipes);
    for (int p = 0; p < numPipes; p++)
    {
        addToSignature(sig, pipeU[p]);
        addToSignature(sig, pipeV[p]);
    }
    for (int i = 0; i < nr; i++)
    {
        for (int j = 0; j < nr; j++) { addToSignature(sig, wMat[i][j]); }
    }
    addToSignature(sig, mult1);
    addToSignature(sig, mult2);
    addToSignature(sig, plansDet);
    addToSignature(sig, detCalls);
    addToSignature(sig, groupsChecked);
    addToSignature(sig, plansGroups);
    return sig;
}

// Prints the pipe list, adjacency matrix A, diagonal of A^2 with degrees, and optional walk matrix W.
// Inputs: nr, pipe list, adj, deg, a2, wMat, showWalks flag. Outputs: writes matrices to cout.
void printPart5Matrices(int nr, int numPipes, const int pipeU[], const int pipeV[], const int adj[][MAX_RES], const int deg[], const long long a2[][MAX_RES], const long long wMat[][MAX_RES], bool showWalks)
{
    cout << numPipes << " pipes:";
    for (int p = 0; p < numPipes; p++) { cout << " " << (char)('A' + pipeU[p]) << (char)('A' + pipeV[p]); }
    cout << endl;
    if (!showWalks) { return; }
    cout << "Matrix A:" << endl;
    for (int i = 0; i < nr; i++)
    {
        for (int j = 0; j < nr; j++) { cout << setw(3) << adj[i][j]; }
        cout << endl;
    }
    cout << "Diagonal of A^2:";
    for (int i = 0; i < nr; i++) { cout << " " << a2[i][i]; }
    cout << "  (pipes per reservoir:";
    for (int i = 0; i < nr; i++) { cout << " " << deg[i]; }
    cout << ")" << endl;
    cout << "Matrix W = A^K (mod 1000003):" << endl;
    for (int i = 0; i < nr; i++)
    {
        for (int j = 0; j < nr; j++) { cout << setw(9) << wMat[i][j]; }
        cout << endl;
    }
}

// Prints walk multiplication counts, Kirchhoff vs group-enumeration plan counts, and optional P5 signature.
// Inputs: mult1/2, walksMatch, plansDet, detCalls, groupsChecked, plansGroups, p5Sig, showAll flag. Outputs: writes summary to cout.
void printPart5Summary(long long mult1, long long mult2, bool walksMatch, long long plansDet, long long detCalls, long long groupsChecked, long long plansGroups, long long p5Sig, bool showAll)
{
    if (showAll)
    {
        cout << "Multiplications: Method 1 = " << mult1 << ", Method 2 = " << mult2 << " (matrices match: " << (walksMatch ? "YES" : "NO") << ")" << endl;
    }
    cout << "Plans by determinant (Kirchhoff): " << plansDet << " (det calls = " << detCalls << ")" << endl;
    cout << "Plans by trying all groups      : " << plansGroups << " (groups checked = " << groupsChecked << ")" << endl;
    if (showAll) { cout << "P5 SIGNATURE = " << p5Sig << endl; }
}

// Runs Part 5 (PIPES): builds network, computes A^K walks two ways, counts spanning plans two ways, and optionally prints report.
// Inputs: id, nr, kWalk, showOutput flag. Outputs: returns P5 signature.
long long runPart5(long long id, int nr, int kWalk, bool showOutput)
{
    int adj[MAX_RES][MAX_RES], pipeU[MAX_PIPES], pipeV[MAX_PIPES], deg[MAX_RES], numPipes = 0;
    long long baseA[MAX_RES][MAX_RES], a2[MAX_RES][MAX_RES], w1[MAX_RES][MAX_RES], w2[MAX_RES][MAX_RES];
    long long mult1 = 0, mult2 = 0, unusedMult = 0, detCalls = 0, groupsChecked = 0;
    buildPipeNetwork(id, nr, adj, pipeU, pipeV, deg, numPipes);
    for (int i = 0; i < nr; i++)
    {
        for (int j = 0; j < nr; j++) { baseA[i][j] = adj[i][j]; }
    }
    matMultMod(nr, baseA, baseA, a2, unusedMult);
    matPowRepeated(nr, baseA, kWalk, w1, mult1);
    matPowRec(nr, baseA, kWalk, w2, mult2);
    long long plansDet = countPlansKirchhoff(nr, adj, deg, detCalls);
    long long plansGroups = countPlansByGroups(nr, numPipes, pipeU, pipeV, groupsChecked);
    long long p5Sig = computeP5Signature(nr, numPipes, pipeU, pipeV, w1, mult1, mult2, plansDet, detCalls, groupsChecked, plansGroups);
    if (showOutput)
    {
        cout << "--- PART 5: CONNECT THE RESERVOIRS ---" << endl;
        printPart5Matrices(nr, numPipes, pipeU, pipeV, adj, deg, a2, w1, true);
        printPart5Summary(mult1, mult2, matricesEqual(nr, w1, w2), plansDet, detCalls, groupsChecked, plansGroups, p5Sig, true);
    }
    return p5Sig;
}

// Lexicographically compares two null-terminated strings (-1 if a < b, 0 if equal, 1 if a > b).
// Inputs: a, b (char arrays). Outputs: returns comparison sign.
int strCompare(const char a[], const char b[])
{
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0')
    {
        if (a[i] != b[i]) { return (a[i] < b[i]) ? -1 : 1; }
        i++;
    }
    if (a[i] == b[i]) { return 0; }
    return (a[i] < b[i]) ? -1 : 1;
}

// Copies null-terminated src string into dst.
// Inputs: dst (output buffer), src (input string). Outputs: overwrites dst.
void strCopy(char dst[], const char src[])
{
    int i = 0;
    while (src[i] != '\0')
    {
        dst[i] = src[i];
        i++;
    }
    dst[i] = '\0';
}

// Converts all lowercase ASCII letters ('a'..'z') in text to uppercase in place.
// Inputs: text (char array). Outputs: uppercases text in place.
void toUpperStr(char text[])
{
    for (int i = 0; text[i] != '\0'; i++)
    {
        if (text[i] >= 'a' && text[i] <= 'z')
        {
            text[i] = (char)(text[i] - 'a' + 'A');
        }
    }
}

// Splits line on whitespace (' ', '\t', '\r') into at most maxWords words.
// Inputs: line, words (output 2D char array), maxWords. Outputs: returns word count stored.
int splitWords(const char line[], char words[][WORD_LEN], int maxWords)
{
    int w = 0, i = 0;
    while (line[i] != '\0' && w < maxWords)
    {
        while (line[i] == ' ' || line[i] == '\t' || line[i] == '\r') { i++; }
        if (line[i] == '\0') { break; }
        int pos = 0;
        while (line[i] != '\0' && line[i] != ' ' && line[i] != '\t' && line[i] != '\r')
        {
            if (pos < WORD_LEN - 1) { words[w][pos++] = line[i]; }
            i++;
        }
        words[w][pos] = '\0';
        w++;
    }
    return w;
}

// Computes Part 0 parameters and optionally prints the parameter table and RNG sanity check.
// Inputs: id, params (output), showOutput flag. Outputs: fills params and returns P0 signature.
long long runPart0(long long id, long long params[], bool showOutput)
{
    computeParameters(id, params);
    long long p0Sig = computeP0Signature(params);
    if (showOutput)
    {
        printParameters(id, params, p0Sig);
        printRngCheck(id);
    }
    return p0Sig;
}

// Generates Part 1 mohallas and optionally prints Part 1 output.
// Inputs: id, n, showOutput flag. Outputs: returns P1 signature.
long long runPart1(long long id, int n, bool showOutput)
{
    int mType[MAX_MOHALLAS], mSize[MAX_MOHALLAS], mRow[MAX_MOHALLAS], mCol[MAX_MOHALLAS];
    char mCode[MAX_MOHALLAS][CODE_LEN];
    long long mDemand[MAX_MOHALLAS], totalDemand = 0;
    generateMohallas(id, n, mType, mSize, mCode, mRow, mCol, mDemand, totalDemand);
    long long p1Sig = computeP1Signature(n, mType, mSize, mCode, mRow, mCol, mDemand, totalDemand);
    if (showOutput) { printPart1(n, mType, mSize, mCode, mRow, mCol, mDemand, totalDemand, p1Sig); }
    return p1Sig;
}

// Writes positive integer num in decimal into buf starting at index pos.
// Inputs: buf, pos (by ref), num (> 0). Outputs: advances pos past written digits.
void appendUintToBuf(char buf[], int& pos, int num)
{
    char digits[12];
    int len = 0;
    while (num > 0)
    {
        digits[len++] = (char)('0' + (num % 10));
        num /= 10;
    }
    for (int k = len - 1; k >= 0; k--) { buf[pos++] = digits[k]; }
}

// Encodes KAREZ + 6-digit ID + ':' + RLE-compressed basin map rows separated by '/'.
// Inputs: id, rows, cols, basinMap, report (output buffer). Outputs: builds null-terminated report string.
void encodeBasinReport(long long id, int rows, int cols, const char basinMap[][MAX_GRID], char report[])
{
    int pos = 0;
    const char prefix[6] = "KAREZ";
    for (int k = 0; k < 5; k++) { report[pos++] = prefix[k]; }
    long long div = 100000;
    for (int d = 0; d < 6; d++) { report[pos++] = (char)('0' + ((id / div) % 10)); div /= 10; }
    report[pos++] = ':';
    for (int r = 0; r < rows; r++)
    {
        if (r > 0) { report[pos++] = '/'; }
        int c = 0;
        while (c < cols)
        {
            char ch = basinMap[r][c];
            int cnt = 1;
            while (c + cnt < cols && basinMap[r][c + cnt] == ch) { cnt++; }
            if (cnt > 1) { appendUintToBuf(report, pos, cnt); }
            report[pos++] = ch;
            c += cnt;
        }
    }
    report[pos] = '\0';
}

// Computes the SMS report polynomial hash modulo 1000000007 using base 131.
// Inputs: text (null-terminated report string). Outputs: returns hash value.
long long computeReportHash(const char text[])
{
    long long h = 0;
    for (int i = 0; text[i] != '\0'; i++)
    {
        h = (h * REPORT_HASH_BASE + (long long)text[i]) % SIG_MOD;
    }
    return h;
}

// Decodes an RLE report back into a temporary grid and verifies exact equality with origMap.
// Inputs: report string, rows, cols, origMap. Outputs: returns true if decoded map matches origMap identically.
bool decodeBasinReport(const char report[], int rows, int cols, const char origMap[][MAX_GRID])
{
    int pos = 0;
    while (report[pos] != '\0' && report[pos] != ':') { pos++; }
    if (report[pos] != ':') { return false; }
    pos++;
    char decoded[MAX_GRID][MAX_GRID];
    int r = 0, c = 0, runLen = 0;
    while (report[pos] != '\0')
    {
        char ch = report[pos++];
        if (ch >= '0' && ch <= '9') { runLen = runLen * 10 + (ch - '0'); }
        else if (ch == '/')
        {
            if (c != cols || runLen != 0 || r + 1 >= rows) { return false; }
            r++; c = 0;
        }
        else
        {
            int cnt = (runLen == 0) ? 1 : runLen;
            runLen = 0;
            if (r >= rows || c + cnt > cols) { return false; }
            for (int k = 0; k < cnt; k++) { decoded[r][c++] = ch; }
        }
    }
    if (r != rows - 1 || c != cols || runLen != 0) { return false; }
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++) { if (decoded[i][j] != origMap[i][j]) { return false; } }
    }
    return true;
}

// Assigns each mohalla to its map basin (or '#' cut off) and distributes each basin's water by Supply Rules.
// Inputs: mohalla data, map dimensions/basinMap/basins, output arrays/totals (by ref). Outputs: computes allocations & totals.
void computeBasinSupply(int n, const long long mDemand[], const int mRow[], const int mCol[], int rows, int cols, const char basinMap[][MAX_GRID], int basinCount, const long long basinWater[], char mohBasin[], long long mohGets[], long long& delivered, int& cutOffCount, long long& waterLeft)
{
    delivered = 0; cutOffCount = 0; waterLeft = 0;
    for (int i = 0; i < n; i++)
    {
        mohBasin[i] = basinMap[(mRow[i] * rows) / 100][(mCol[i] * cols) / 100];
        mohGets[i] = 0;
        if (mohBasin[i] == '#') { cutOffCount++; }
    }
    for (int b = 0; b < basinCount; b++)
    {
        char bChar = basinLabel(b);
        int idxList[MAX_MOHALLAS], cnt = 0;
        long long demList[MAX_MOHALLAS], allocList[MAX_MOHALLAS], totDem = 0;
        for (int i = 0; i < n; i++)
        {
            if (mohBasin[i] == bChar) { idxList[cnt] = i; demList[cnt] = mDemand[i]; totDem += mDemand[i]; cnt++; }
        }
        if (cnt == 0) { waterLeft += basinWater[b]; continue; }
        if (totDem <= basinWater[b])
        {
            for (int k = 0; k < cnt; k++) { mohGets[idxList[k]] = demList[k]; delivered += demList[k]; }
            waterLeft += (basinWater[b] - totDem);
        }
        else
        {
            runPolicyB(cnt, demList, totDem, basinWater[b], allocList);
            for (int k = 0; k < cnt; k++) { mohGets[idxList[k]] = allocList[k]; delivered += allocList[k]; }
        }
    }
}

// Computes the P6 signature from report length, SMS count, hash, mohalla basins/allocations, delivered, and waterLeft.
// Inputs: repLen, smsNeeded, hashVal, n, mohBasin, mohGets, delivered, waterLeft. Outputs: returns P6 signature.
long long computeP6Signature(int repLen, int smsNeeded, long long hashVal, int n, const char mohBasin[], const long long mohGets[], long long delivered, long long waterLeft)
{
    long long sig = 0;
    addToSignature(sig, repLen);
    addToSignature(sig, smsNeeded);
    addToSignature(sig, hashVal);
    for (int i = 0; i < n; i++)
    {
        addToSignature(sig, (long long)mohBasin[i]);
        addToSignature(sig, mohGets[i]);
    }
    addToSignature(sig, delivered);
    addToSignature(sig, waterLeft);
    return sig;
}

// Prints the Part 6 SMS report metadata, round-trip check, basin supply table, totals, and P6 signature.
// Inputs: report details, n, mohalla/supply arrays, totals, p6Sig. Outputs: writes Part 6 report to cout.
void printPart6Report(const char report[], int repLen, int smsNeeded, long long hashVal, bool roundTripOk, int n, const char mCode[][CODE_LEN], const char mohBasin[], const long long mDemand[], const long long mohGets[], long long delivered, int cutOffCount, long long waterLeft, long long p6Sig)
{
    cout << "--- PART 6: THE CONTROL ROOM REPORT ---" << endl;
    cout << "SMS report: " << report << endl;
    cout << "Length = " << repLen << ", SMS needed = " << smsNeeded << ", hash = " << hashVal << endl;
    cout << "ROUND TRIP: " << (roundTripOk ? "OK" : "FAILED") << endl;
    cout << setw(4) << "No." << setw(9) << "Code" << setw(7) << "Basin" << setw(10) << "Demand" << setw(11) << "Received" << setw(9) << "Percent" << endl;
    for (int i = 0; i < n; i++)
    {
        int pct = (int)((mohGets[i] * 100) / mDemand[i]);
        char bStr[2];
        bStr[0] = mohBasin[i];
        bStr[1] = '\0';
        cout << setw(4) << (i + 1) << setw(9) << mCode[i] << setw(7) << (mohBasin[i] == '#' ? "CUTOFF" : bStr) << setw(10) << mDemand[i] << setw(11) << mohGets[i] << setw(8) << pct << "%" << endl;
    }
    cout << "Total delivered = " << delivered << " litres, cut off = " << cutOffCount << ", water left = " << waterLeft << " litres" << endl;
    cout << "P6 SIGNATURE = " << p6Sig << endl;
}

// Executes Part 6 (REPORT): builds Part 1 and Part 4 data, builds SMS report, allocates basin supply, and computes P6.
// Inputs: id, params array, showOutput flag. Outputs: returns P6 signature.
long long runPart6(long long id, const long long params[], bool showOutput)
{
    int n = (int)params[P_N], rows = (int)params[P_R], cols = (int)params[P_C];
    int mType[MAX_MOHALLAS], mSize[MAX_MOHALLAS], mRow[MAX_MOHALLAS], mCol[MAX_MOHALLAS];
    char mCode[MAX_MOHALLAS][CODE_LEN], flowMap[MAX_GRID][MAX_GRID], basinMap[MAX_GRID][MAX_GRID], mohBasin[MAX_MOHALLAS], report[MAX_REPORT_LEN];
    long long mDemand[MAX_MOHALLAS], totalDemand = 0, mohGets[MAX_MOHALLAS], delivered = 0, waterLeft = 0;
    int h[MAX_GRID][MAX_GRID], cellKind[MAX_GRID][MAX_GRID], rain[MAX_GRID][MAX_GRID], sr[MAX_GRID][MAX_GRID], sc[MAX_GRID][MAX_GRID];
    int bCnt = 0, bR[MAX_BASINS], bC[MAX_BASINS], bH[MAX_BASINS], bW[MAX_BASINS], bCells[MAX_BASINS], cutOff = 0;
    long long bWat[MAX_BASINS], cm = 0, cnm = 0;
    generateMohallas(id, n, mType, mSize, mCode, mRow, mCol, mDemand, totalDemand);
    buildValleyMap(id, rows, cols, (int)params[P_SM], (int)params[P_KW], (int)params[P_KB], h, cellKind, rain);
    computeFlowsAndSinks(rows, cols, (int)params[P_DIR], h, cellKind, rain, flowMap, sr, sc, bCnt, bR, bC, bH, bW, bCells, bWat, cm, cnm);
    sortBasins(bCnt, bR, bC, bH, bW, bCells, bWat);
    fillBasinMap(rows, cols, cellKind, sr, sc, bCnt, bR, bC, basinMap);
    encodeBasinReport(id, rows, cols, basinMap, report);
    int repLen = strLength(report), smsNeeded = (repLen + SMS_MAX_CHARS - 1) / SMS_MAX_CHARS;
    long long hashVal = computeReportHash(report);
    bool rtOk = decodeBasinReport(report, rows, cols, basinMap);
    computeBasinSupply(n, mDemand, mRow, mCol, rows, cols, basinMap, bCnt, bWat, mohBasin, mohGets, delivered, cutOff, waterLeft);
    long long p6Sig = computeP6Signature(repLen, smsNeeded, hashVal, n, mohBasin, mohGets, delivered, waterLeft);
    if (showOutput) { printPart6Report(report, repLen, smsNeeded, hashVal, rtOk, n, mCode, mohBasin, mDemand, mohGets, delivered, cutOff, waterLeft, p6Sig); }
    return p6Sig;
}

// Sorts mohalla indices 0..n-1 in ascending alphabetical order of mCode for binary search.
// Inputs: n, mCode array, order (output). Outputs: fills order[0..n-1].
void sortCodesAsc(int n, const char mCode[][CODE_LEN], int order[])
{
    for (int i = 0; i < n; i++) { order[i] = i; }
    for (int i = 0; i < n - 1; i++)
    {
        int best = i;
        for (int j = i + 1; j < n; j++)
        {
            if (strCompare(mCode[order[j]], mCode[order[best]]) < 0) { best = j; }
        }
        int tmp = order[i]; order[i] = order[best]; order[best] = tmp;
    }
}

// Searches Part 1 mohallas by uppercase code using binary search and prints match + comparison count.
// Inputs: id, n, rawCode token. Outputs: writes FIND result to cout.
void runFindCommand(long long id, int n, const char rawCode[])
{
    int mType[MAX_MOHALLAS], mSize[MAX_MOHALLAS], mRow[MAX_MOHALLAS], mCol[MAX_MOHALLAS], order[MAX_MOHALLAS];
    char mCode[MAX_MOHALLAS][CODE_LEN], target[WORD_LEN];
    long long mDemand[MAX_MOHALLAS], totalDemand = 0;
    strCopy(target, rawCode);
    toUpperStr(target);
    generateMohallas(id, n, mType, mSize, mCode, mRow, mCol, mDemand, totalDemand);
    sortCodesAsc(n, mCode, order);
    int lo = 0, hi = n - 1, foundIdx = -1, comps = 0;
    while (lo <= hi)
    {
        int mid = (lo + hi) / 2;
        comps++;
        int cmp = strCompare(mCode[order[mid]], target);
        if (cmp == 0) { foundIdx = order[mid]; break; }
        else if (cmp < 0) { lo = mid + 1; }
        else { hi = mid - 1; }
    }
    if (foundIdx != -1)
    {
        cout << "FIND " << target << ": mohalla " << (foundIdx + 1) << " (" << mCode[foundIdx] << ", type " << typeLetter(mType[foundIdx]) << ", size " << mSize[foundIdx] << ", demand " << mDemand[foundIdx] << ", loc (" << mRow[foundIdx] << "," << mCol[foundIdx] << ")), " << comps << " comparisons" << endl;
    }
    else { cout << "FIND " << target << ": NOT FOUND (" << comps << " comparisons)" << endl; }
}

// Reads rows lines of cols non-negative integers from stdin for TESTMAP r c.
// Inputs: rows, cols, h/cellKind/rain (outputs). Outputs: returns true on valid grid input.
bool readTestMapGrid(int rows, int cols, int h[][MAX_GRID], int cellKind[][MAX_GRID], int rain[][MAX_GRID])
{
    char line[LINE_BUF_SIZE], words[MAX_WORDS][WORD_LEN];
    for (int i = 0; i < rows; i++)
    {
        if (!cin.getline(line, LINE_BUF_SIZE)) { cout << "ERROR: missing value" << endl; return false; }
        int wc = splitWords(line, words, MAX_WORDS);
        if (wc < cols) { cout << "ERROR: missing value" << endl; return false; }
        for (int j = 0; j < cols; j++)
        {
            long long val = 0;
            if (!parseNonNegInt(words[j], 0, strLength(words[j]), val)) { cout << "ERROR: bad number" << endl; return false; }
            h[i][j] = (int)val; cellKind[i][j] = CELL_NORMAL; rain[i][j] = 0;
        }
    }
    return true;
}

// Handles TESTMAP r c: validates dimensions, reads grid, and prints flow map, basin map, table, and call counts.
// Inputs: dirOrder, words, wordCount. Outputs: writes TESTMAP results or error to cout.
void runTestMapCommand(int dirOrder, const char words[][WORD_LEN], int wordCount)
{
    if (wordCount < 3) { cout << "ERROR: missing value" << endl; return; }
    long long rVal = 0, cVal = 0;
    if (!parseNonNegInt(words[1], 0, strLength(words[1]), rVal) || !parseNonNegInt(words[2], 0, strLength(words[2]), cVal))
    {
        cout << "ERROR: bad number" << endl; return;
    }
    if (rVal < 1 || rVal > MAX_GRID || cVal < 1 || cVal > MAX_GRID) { cout << "ERROR: bad number" << endl; return; }
    int rows = (int)rVal, cols = (int)cVal;
    int h[MAX_GRID][MAX_GRID], cellKind[MAX_GRID][MAX_GRID], rain[MAX_GRID][MAX_GRID], sr[MAX_GRID][MAX_GRID], sc[MAX_GRID][MAX_GRID];
    char flowMap[MAX_GRID][MAX_GRID], basinMap[MAX_GRID][MAX_GRID];
    int bCnt = 0, bR[MAX_BASINS], bC[MAX_BASINS], bH[MAX_BASINS], bW[MAX_BASINS], bCells[MAX_BASINS];
    long long bWat[MAX_BASINS], cm = 0, cnm = 0;
    if (!readTestMapGrid(rows, cols, h, cellKind, rain)) { return; }
    computeFlowsAndSinks(rows, cols, dirOrder, h, cellKind, rain, flowMap, sr, sc, bCnt, bR, bC, bH, bW, bCells, bWat, cm, cnm);
    sortBasins(bCnt, bR, bC, bH, bW, bCells, bWat);
    fillBasinMap(rows, cols, cellKind, sr, sc, bCnt, bR, bC, basinMap);
    printPart4Maps(rows, cols, h, flowMap, basinMap, false);
    printPart4Summary(bCnt, bR, bC, bH, bW, bCells, bWat, cm, cnm, 0, false);
}

// Handles TESTPIPES n m: reads m pipes like A B, counts spanning plans two ways, and prints results.
// Inputs: words, wordCount. Outputs: writes TESTPIPES output or error to cout.
void runTestPipesCommand(const char words[][WORD_LEN], int wordCount)
{
    if (wordCount < 3) { cout << "ERROR: missing value" << endl; return; }
    long long nVal = 0, mVal = 0;
    if (!parseNonNegInt(words[1], 0, strLength(words[1]), nVal) || !parseNonNegInt(words[2], 0, strLength(words[2]), mVal))
    {
        cout << "ERROR: bad number" << endl; return;
    }
    if (nVal < 1 || nVal > MAX_RES || mVal < 0 || mVal > (nVal * (nVal - 1)) / 2) { cout << "ERROR: bad number" << endl; return; }
    int nr = (int)nVal, m = (int)mVal, adj[MAX_RES][MAX_RES], pipeU[MAX_PIPES], pipeV[MAX_PIPES], deg[MAX_RES], numPipes = 0;
    long long dummyA2[MAX_RES][MAX_RES], dummyW[MAX_RES][MAX_RES], detCalls = 0, groupsChecked = 0;
    char line[LINE_BUF_SIZE], pWords[MAX_WORDS][WORD_LEN];
    for (int i = 0; i < nr; i++) { for (int j = 0; j < nr; j++) { adj[i][j] = 0; dummyA2[i][j] = 0; dummyW[i][j] = 0; } }
    for (int e = 0; e < m; e++)
    {
        if (!cin.getline(line, LINE_BUF_SIZE) || splitWords(line, pWords, MAX_WORDS) < 2) { cout << "ERROR: missing value" << endl; return; }
        toUpperStr(pWords[0]); toUpperStr(pWords[1]);
        int u = pWords[0][0] - 'A', v = pWords[1][0] - 'A';
        if (strLength(pWords[0]) != 1 || strLength(pWords[1]) != 1 || u < 0 || u >= nr || v < 0 || v >= nr || u == v) { cout << "ERROR: bad number" << endl; return; }
        adj[u][v] = 1; adj[v][u] = 1;
    }
    extractPipeList(nr, adj, pipeU, pipeV, deg, numPipes);
    long long plansDet = countPlansKirchhoff(nr, adj, deg, detCalls);
    long long plansGroups = countPlansByGroups(nr, numPipes, pipeU, pipeV, groupsChecked);
    printPart5Matrices(nr, numPipes, pipeU, pipeV, adj, deg, dummyA2, dummyW, false);
    printPart5Summary(0, 0, true, plansDet, detCalls, groupsChecked, plansGroups, 0, false);
}

// Runs Parts 0..6 and fills sigs[0..6], optionally printing all parts.
// Inputs: id, params, sigs (output array of 7), showOutput flag. Outputs: fills sigs[0..6].
void computeAllSignatures(long long id, const long long params[], long long sigs[], bool showOutput)
{
    int n = (int)params[P_N];
    long long pArr[PARAM_COUNT];
    sigs[0] = runPart0(id, pArr, showOutput);
    int mType[MAX_MOHALLAS], mSize[MAX_MOHALLAS], mRow[MAX_MOHALLAS], mCol[MAX_MOHALLAS];
    char mCode[MAX_MOHALLAS][CODE_LEN];
    long long mDemand[MAX_MOHALLAS], totalDemand = 0;
    generateMohallas(id, n, mType, mSize, mCode, mRow, mCol, mDemand, totalDemand);
    sigs[1] = computeP1Signature(n, mType, mSize, mCode, mRow, mCol, mDemand, totalDemand);
    if (showOutput) { printPart1(n, mType, mSize, mCode, mRow, mCol, mDemand, totalDemand, sigs[1]); }
    sigs[2] = runPart2(n, (int)params[P_PCT], (int)params[P_VAR], mType, mDemand, totalDemand, showOutput);
    sigs[3] = runPart3(id, (int)params[P_M], params[P_Q], showOutput);
    sigs[4] = runPart4(id, (int)params[P_R], (int)params[P_C], (int)params[P_SM], (int)params[P_DIR], (int)params[P_KW], (int)params[P_KB], showOutput);
    sigs[5] = runPart5(id, (int)params[P_NR], (int)params[P_K], showOutput);
    sigs[6] = runPart6(id, params, showOutput);
}

// Prints P0..P6 signatures followed by the combined FINAL signature.
// Inputs: sigs[0..6]. Outputs: writes all 8 signature lines to cout.
void printAllSignatures(const long long sigs[])
{
    long long finalSig = 0;
    for (int p = 0; p < PART_SIG_COUNT; p++)
    {
        addToSignature(finalSig, sigs[p]);
        cout << "P" << p << " SIGNATURE = " << sigs[p] << endl;
    }
    cout << "FINAL = " << finalSig << endl;
}

// Maps an uppercase command word to its integer CMD_* constant (0 if unknown).
// Inputs: upperCmd. Outputs: returns command constant.
int matchCommandId(const char upperCmd[])
{
    if (strEquals(upperCmd, "ID")) { return CMD_ID; }
    if (strEquals(upperCmd, "PARAM")) { return CMD_PARAM; }
    if (strEquals(upperCmd, "PEOPLE")) { return CMD_PEOPLE; }
    if (strEquals(upperCmd, "SHARE")) { return CMD_SHARE; }
    if (strEquals(upperCmd, "TANKER")) { return CMD_TANKER; }
    if (strEquals(upperCmd, "MAP")) { return CMD_MAP; }
    if (strEquals(upperCmd, "PIPES")) { return CMD_PIPES; }
    if (strEquals(upperCmd, "REPORT")) { return CMD_REPORT; }
    if (strEquals(upperCmd, "FIND")) { return CMD_FIND; }
    if (strEquals(upperCmd, "TESTMAP")) { return CMD_TESTMAP; }
    if (strEquals(upperCmd, "TESTPIPES")) { return CMD_TESTPIPES; }
    if (strEquals(upperCmd, "ALL")) { return CMD_ALL; }
    if (strEquals(upperCmd, "SIGN")) { return CMD_SIGN; }
    if (strEquals(upperCmd, "HELP")) { return CMD_HELP; }
    if (strEquals(upperCmd, "QUIT")) { return CMD_QUIT; }
    return CMD_UNKNOWN;
}

// Prints all valid control-room commands and their brief descriptions.
// Inputs: none. Outputs: writes command help list to cout.
void printHelp()
{
    cout << "Commands: ID n | PARAM | PEOPLE | SHARE | TANKER | MAP | PIPES | REPORT | FIND code | TESTMAP r c | TESTPIPES n m | ALL | SIGN | HELP | QUIT" << endl;
}

// Executes one validated command using a switch statement and updates state if needed.
// Inputs: cmd, words, wordCount, hasId/id/params/sigs/running (by ref). Outputs: performs command action.
void dispatchCommand(int cmd, const char words[][WORD_LEN], int wordCount, bool& hasId, long long& id, long long params[], long long sigs[], bool& running)
{
    switch (cmd)
    {
        case CMD_ID:
            if (wordCount < 2) { cout << "ERROR: missing value" << endl; break; }
            if (parseIdLine(words[1], id))
            {
                hasId = true; computeParameters(id, params); computeAllSignatures(id, params, sigs, false);
                runPart0(id, params, true);
            }
            break;
        case CMD_PARAM: runPart0(id, params, true); break;
        case CMD_PEOPLE: runPart1(id, (int)params[P_N], true); break;
        case CMD_SHARE:
        {
            int mT[MAX_MOHALLAS], mS[MAX_MOHALLAS], mR[MAX_MOHALLAS], mC[MAX_MOHALLAS];
            char mCd[MAX_MOHALLAS][CODE_LEN]; long long mD[MAX_MOHALLAS], totD = 0;
            generateMohallas(id, (int)params[P_N], mT, mS, mCd, mR, mC, mD, totD);
            runPart2((int)params[P_N], (int)params[P_PCT], (int)params[P_VAR], mT, mD, totD, true);
            break;
        }
        case CMD_TANKER: runPart3(id, (int)params[P_M], params[P_Q], true); break;
        case CMD_MAP: runPart4(id, (int)params[P_R], (int)params[P_C], (int)params[P_SM], (int)params[P_DIR], (int)params[P_KW], (int)params[P_KB], true); break;
        case CMD_PIPES: runPart5(id, (int)params[P_NR], (int)params[P_K], true); break;
        case CMD_REPORT: runPart6(id, params, true); break;
        case CMD_FIND:
            if (wordCount < 2) { cout << "ERROR: missing value" << endl; break; }
            runFindCommand(id, (int)params[P_N], words[1]); break;
        case CMD_TESTMAP: runTestMapCommand((int)params[P_DIR], words, wordCount); break;
        case CMD_TESTPIPES: runTestPipesCommand(words, wordCount); break;
        case CMD_ALL: computeAllSignatures(id, params, sigs, true); printAllSignatures(sigs); break;
        case CMD_SIGN: printAllSignatures(sigs); break;
        case CMD_HELP: printHelp(); break;
        case CMD_QUIT: running = false; break;
        default: cout << "ERROR: unknown command" << endl; break;
    }
}

// Reads and processes control-room command lines until QUIT or end of input.
// Inputs: stdin command lines. Outputs: echoes >> command lines and runs actions.
void runControlRoom()
{
    char line[LINE_BUF_SIZE], words[MAX_WORDS][WORD_LEN], cmdUpper[WORD_LEN];
    bool hasId = false, running = true;
    long long id = 0, params[PARAM_COUNT], sigs[PART_SIG_COUNT];
    for (int i = 0; i < PARAM_COUNT; i++) { params[i] = 0; }
    for (int i = 0; i < PART_SIG_COUNT; i++) { sigs[i] = 0; }
    while (running && cin.getline(line, LINE_BUF_SIZE))
    {
        cout << ">> " << line << endl;
        int wc = splitWords(line, words, MAX_WORDS);
        if (wc == 0) { continue; }
        strCopy(cmdUpper, words[0]);
        toUpperStr(cmdUpper);
        int cmd = matchCommandId(cmdUpper);
        if (cmd == CMD_UNKNOWN) { cout << "ERROR: unknown command" << endl; continue; }
        if (cmd != CMD_ID && cmd != CMD_HELP && cmd != CMD_QUIT && !hasId)
        {
            cout << "ERROR: give ID first" << endl; continue;
        }
        dispatchCommand(cmd, words, wc, hasId, id, params, sigs, running);
    }
}
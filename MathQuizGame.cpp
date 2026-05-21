/*
    Math Quiz Game
    -------------------------
    This program generates math questions based on:
    - Difficulty level (Easy, Medium, Hard, Mix)
    - Operation type (Add, Sub, Mult, Div, Mix)

    The user answers questions and gets a final score.

    Author: Mohamed Hadad
*/
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

// Enums And Structurs
enum enQuestionsLevel { Easy = 1, Med, Hard, Mix };
enum enOperation { Add = 1, Sub, Mult, Div, MixOp };
struct stQuestionInfo
{
    int Num1;
    int Num2;
    enOperation OperationType;
    enQuestionsLevel QuestionLevel;
    int CorrectAnswer;
    int UserAnswer;
    bool AnswerResult = false;
};
struct stQuizInfo
{
    stQuestionInfo QuesList[100];
    enQuestionsLevel QuestionsLevel;
    enOperation OpType;
    short NumOfQuestions;
    short CorrectAnswers = 0;
    short WrongAnswers = 0;
    bool IsPass = false;
};

// Read Questions Info Functions
short HowManyQuestions()
{
    short NumOfQuestions;
    do {

        cout << "How Many Questions Do You Want ? ";
        cin >> NumOfQuestions;

    } while (NumOfQuestions < 1 || NumOfQuestions > 10);

    return NumOfQuestions;
}
enQuestionsLevel ReadQuestionsLevel()
{
    short QuestionsLevel;
    cout << "\nEnter Difficulty Level ([1] Easy, [2] Medium, [3] Hard, [4] Mix) : ";
    cin >> QuestionsLevel;
    return (enQuestionsLevel)QuestionsLevel;
}
enOperation ReadOperationType()
{
    short OperationType;
    cout << "\nEnter Operation Type ([1] Add, [2] Subtract, [3] Multiply, [4] Divide, [5] Mix) : ";
    cin >> OperationType;
    return (enOperation)OperationType;
}

// Generate Random Question Functions
int RandomNum(int From, int To)
{
    int RandNum = rand() % (To - From + 1) + From;
    return RandNum;
}
int SimpleCalculator(int Num1, int Num2, enOperation OpType)
{

    switch (OpType) {
    case Add:
        return Num1 + Num2;
        break;
    case Sub:
        return Num1 - Num2;
        break;
    case Mult:
        return Num1 * Num2;
        break;
    case Div:
        return (Num2 != 0) ? (Num1 / Num2) : 0;
        break;
    default:
        return Num1 + Num2;
        break;
    }

}
stQuestionInfo GenerateQuestion(enQuestionsLevel QuestionLevel, enOperation OpType)
{

    stQuestionInfo QuesInfo;

    if (QuestionLevel == enQuestionsLevel::Mix)
        QuestionLevel = (enQuestionsLevel)RandomNum(1, 3);

    if (OpType == enOperation::MixOp)
        OpType = (enOperation)RandomNum(1, 4);

    QuesInfo.OperationType = OpType;
    QuesInfo.QuestionLevel = QuestionLevel;

    switch (QuesInfo.QuestionLevel) {
    case Easy:
        QuesInfo.Num1 = RandomNum(2, 10);
        QuesInfo.Num2 = RandomNum(2, 10);
        break;
    case Med:
        QuesInfo.Num1 = RandomNum(10, 50);
        QuesInfo.Num2 = RandomNum(10, 50);
        break;
    case Hard:
        QuesInfo.Num1 = RandomNum(50, 100);
        QuesInfo.Num2 = RandomNum(50, 100);
        break;
    }

    QuesInfo.CorrectAnswer = SimpleCalculator(QuesInfo.Num1, QuesInfo.Num2, QuesInfo.OperationType);

    return QuesInfo;
}
void GenerateQuizQuestions(stQuizInfo& Quiz)
{
    for (short Question = 0; Question < Quiz.NumOfQuestions; Question++)
        Quiz.QuesList[Question] = GenerateQuestion(Quiz.QuestionsLevel, Quiz.OpType);
}

// Print Questions, Get Answers From User, Correct Wrong Answer, Store Data in QuestionList Functions
void SetAnswerScreenColor(bool CheckAnswer)
{
    if (CheckAnswer)
        system("color 27"); //Green Screen
    else {
        system("color 47"); //Red Screen
        cout << "\a"; //Allert
    }
}
char GetOpTypeSymbol(enOperation OpType)
{
    switch (OpType) {
    case Add:
        return '+';
        break;
    case Sub:
        return '-';
        break;
    case Mult:
        return '*';
        break;
    case Div:
        return '/';
        break;
    default:
        return '+';
        break;
    }
}
void PrintQuestion(stQuizInfo Quiz, short QuesNum)
{
    cout << "\n\n";
    cout << "Question [" << QuesNum + 1 << " / " << Quiz.NumOfQuestions << "]\n";
    cout << "____________________________\n\n";
    cout << Quiz.QuesList[QuesNum].Num1 << " ";
    cout << " ";
    cout << GetOpTypeSymbol(Quiz.QuesList[QuesNum].OperationType);
    cout << " ";
    cout << Quiz.QuesList[QuesNum].Num2;
    cout << " = ";
}
void CorrectUserAnswer(stQuizInfo& Quiz, short QuesNum)
{
    if (Quiz.QuesList[QuesNum].UserAnswer != Quiz.QuesList[QuesNum].CorrectAnswer) {
        Quiz.QuesList[QuesNum].AnswerResult = false;
        Quiz.WrongAnswers++;
        cout << "Wrong Answer :-(\n";
        cout << "The Correct Answer = " << Quiz.QuesList[QuesNum].CorrectAnswer << '\n';

    }
    else
    {
        Quiz.QuesList[QuesNum].AnswerResult = true;
        Quiz.CorrectAnswers++;
        cout << "Correct Answer :-)\n";
    }
    SetAnswerScreenColor(Quiz.QuesList[QuesNum].AnswerResult);
}
void AskAndCorrectQuesListAns(stQuizInfo& Quiz)
{
    for (short QuesNum = 0; QuesNum < Quiz.NumOfQuestions; QuesNum++) {
        PrintQuestion(Quiz, QuesNum);
        cin >> Quiz.QuesList[QuesNum].UserAnswer;
        CorrectUserAnswer(Quiz, QuesNum);
    }
    Quiz.IsPass = (Quiz.CorrectAnswers >= ((float)Quiz.NumOfQuestions / 2));
}

// Final Result Functions
string PassOrNot(bool IsPass)
{
    if (IsPass)
        return "PASS -:)";
    else
        return "FAILED -:(";
}
string GetQuestionsLevelName(enQuestionsLevel QuestionsLevel)
{
    switch (QuestionsLevel) {
    case Easy: return "Easy";
    case Med: return "Medium";
    case Hard: return "Hard";
    case Mix: return "Mix";
    default: return "Unknown";
    }
}
string GetOperationName(enOperation Operation)
{
    switch (Operation) {
    case Add: return "Add";
    case Sub: return "Subtract";
    case Mult: return "Multiply";
    case Div: return "Divide";
    case MixOp: return "Mix";
    default: return "Unknown";
    }
}
void SetQuizResultScreenColor(bool IsPass)
{
    if (IsPass)
        system("color 27"); //Green Screen
    else {
        system("color 47"); //Red Screen
        cout << "\a"; //Alert
    }

}
void PrintQuizResult(stQuizInfo Quiz)
{

    SetQuizResultScreenColor(Quiz.IsPass);

    cout << "\n________________________________________________________________\n";
    cout << "\n                    Final Result Is " << PassOrNot(Quiz.IsPass);
    cout << "\n________________________________________________________________\n";
    cout << "\nNumber Of Questions : " << Quiz.NumOfQuestions;
    cout << "\nQuestions Level     : " << GetQuestionsLevelName(Quiz.QuestionsLevel);
    cout << "\nOperation Type      : " << GetOperationName(Quiz.OpType);
    cout << "\nCorrect Answers     : " << Quiz.CorrectAnswers;
    cout << "\nWrong Answers       : " << Quiz.WrongAnswers;
    cout << "\n________________________________________________________________\n";
}

// Clear Screen Function
void ClearScreen()
{
    system("cls");
    system("color 0F");
}

// Start Math Game Functions
void PlayMathGame()
{

    stQuizInfo Quiz;
    Quiz.NumOfQuestions = HowManyQuestions();
    Quiz.QuestionsLevel = ReadQuestionsLevel();
    Quiz.OpType = ReadOperationType();

    GenerateQuizQuestions(Quiz);
    AskAndCorrectQuesListAns(Quiz);

    PrintQuizResult(Quiz);
}
void StartGame()
{
    char PlayAgain = 'Y';
    do {
        ClearScreen();
        PlayMathGame();

        cout << "\n\nDo You Want To Play Again (Y/N) ? ";
        cin >> PlayAgain;

    } while (PlayAgain == 'Y' || PlayAgain == 'y');

}

int main()
{
    srand((unsigned)time(NULL));

    StartGame();

    return 0;
}

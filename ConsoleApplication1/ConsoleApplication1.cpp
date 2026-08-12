#include <windows.h>
#include <sapi.h>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

void ShowSettings(ISpVoice* pVoice) {
    IEnumSpObjectTokens* pEnum = NULL;

    if (SUCCEEDED(CoCreateInstance(CLSID_SpObjectTokenCategory, NULL, CLSCTX_INPROC_SERVER, IID_ISpObjectTokenCategory, (void**)&pEnum))) {
        ISpObjectTokenCategory* pCategory = (ISpObjectTokenCategory*)pEnum;
        pCategory->SetId(SPCAT_VOICES, FALSE);

        IEnumSpObjectTokens* pEnumTokens = NULL;
        if (SUCCEEDED(pCategory->EnumTokens(NULL, NULL, &pEnumTokens))) {
            ULONG count = 0;
            pEnumTokens->GetCount(&count);

            cout << "\n========================================" << endl;
            cout << "               SETTINGS                 " << endl;
            cout << "========================================" << endl;
            cout << "Available Voices on your system:" << endl;

            vector<ISpObjectToken*> tokens;
            for (ULONG i = 0; i < count; i++) {
                ISpObjectToken* pToken = NULL;
                pEnumTokens->Next(1, &pToken, NULL);
                if (pToken) {
                    LPWSTR pDescription = NULL;
                    if (SUCCEEDED(pToken->GetStringValue(NULL, &pDescription))) {
                        wcout << i + 1 << L". " << pDescription << endl;
                        CoTaskMemFree(pDescription);
                    }
                    tokens.push_back(pToken);
                }
            }

            cout << "\nChoose a voice number (or 0 to skip): ";
            unsigned int choice;
            cin >> choice;
            if (choice > 0 && choice <= tokens.size()) {
                pVoice->SetVoice(tokens[choice - 1]);
                cout << "-> Voice changed successfully!" << endl;
            }

            for (auto t : tokens) t->Release();
            pEnumTokens->Release();
        }
        pCategory->Release();
    }

    long rate = 0;
    pVoice->GetRate(&rate);
    cout << "Current Speed (-10 to 10): " << rate << "\nEnter new speed (-10 to 10) or 99 to skip: ";
    long newRate;
    cin >> newRate;
    if (newRate >= -10 && newRate <= 10) pVoice->SetRate(newRate);

    USHORT volume = 100;
    pVoice->GetVolume(&volume);
    cout << "Current Volume (0 to 100): " << volume << "\nEnter new volume (0 to 100) or 999 to skip: ";
    USHORT newVolume;
    cin >> newVolume;
    if (newVolume <= 100) pVoice->SetVolume(newVolume);

    cout << "========================================\n" << endl;
}

int wmain(int argc, wchar_t** argv)
{
    if (argc < 2) {
        cout << "Usage: say [your text here]" << endl;
        cout << "   or: say settings" << endl;
        return 0;
    }

    ISpVoice* pVoice = NULL;
    if (FAILED(CoInitialize(NULL))) return 1;
    if (FAILED(CoCreateInstance(CLSID_SpVoice, NULL, CLSCTX_ALL, IID_PPV_ARGS(&pVoice)))) {
        CoUninitialize();
        return 1;
    }

    wstring firstArg = argv[1];

    if (firstArg == L"settings") {
        ShowSettings(pVoice);
    }
    else {
        wstring fullText = L"";
        for (int i = 1; i < argc; i++) {
            fullText += argv[i];
            if (i < argc - 1) {
                fullText += L" "; 
            }
        }

        pVoice->Speak(fullText.c_str(), 0, NULL);
    }

    pVoice->Release();
    CoUninitialize();
    return 0;
}

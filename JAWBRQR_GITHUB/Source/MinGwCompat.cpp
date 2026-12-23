/*
    JAWBRQR — LEX EDITION
    MinGwCompat.cpp — uniquement compilé lors d'une compilation croisée MinGW
    (voir CMakeLists.txt, condition MINGW).

    MinGW-w64 fournit __uuidof via le gabarit __mingw_uuidof<T>(). JUCE utilise
    parfois l'opérateur sur une expression dont le type est juce::ComSmartPtr<T>,
    ce qui génère une référence au gabarit non spécialisé pour ce type.
    On fournit ici les deux spécialisations manquantes.
    Avec MSVC (compilation Windows normale), ce fichier n'est pas compilé.
*/

#if defined (__MINGW32__)

 #include <windows.h>
 #include <dxgi.h>

namespace juce { template <typename T> class ComSmartPtr; }

template <>
const GUID& __mingw_uuidof<juce::ComSmartPtr<IDXGISurface>>()
{
    static const GUID g = __uuidof (IDXGISurface);
    return g;
}

template <>
const GUID& __mingw_uuidof<juce::ComSmartPtr<IDXGIDevice>>()
{
    static const GUID g = __uuidof (IDXGIDevice);
    return g;
}

#endif


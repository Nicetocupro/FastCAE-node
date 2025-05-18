
#ifndef MVVM_VIEW_EXPORT_H
#define MVVM_VIEW_EXPORT_H

#ifdef MVVM_VIEW_STATIC_DEFINE
#  define MVVM_VIEW_EXPORT
#  define MVVM_VIEW_NO_EXPORT
#else
#  ifndef MVVM_VIEW_EXPORT
#    ifdef mvvm_view_EXPORTS
        /* We are building this library */
#      define MVVM_VIEW_EXPORT __declspec(dllexport)
#    else
        /* We are using this library */
#      define MVVM_VIEW_EXPORT __declspec(dllimport)
#    endif
#  endif

#  ifndef MVVM_VIEW_NO_EXPORT
#    define MVVM_VIEW_NO_EXPORT 
#  endif
#endif

#ifndef MVVM_VIEW_DEPRECATED
#  define MVVM_VIEW_DEPRECATED __declspec(deprecated)
#endif

#ifndef MVVM_VIEW_DEPRECATED_EXPORT
#  define MVVM_VIEW_DEPRECATED_EXPORT MVVM_VIEW_EXPORT MVVM_VIEW_DEPRECATED
#endif

#ifndef MVVM_VIEW_DEPRECATED_NO_EXPORT
#  define MVVM_VIEW_DEPRECATED_NO_EXPORT MVVM_VIEW_NO_EXPORT MVVM_VIEW_DEPRECATED
#endif

/* NOLINTNEXTLINE(readability-avoid-unconditional-preprocessor-if) */
#if 0 /* DEFINE_NO_DEPRECATED */
#  ifndef MVVM_VIEW_NO_DEPRECATED
#    define MVVM_VIEW_NO_DEPRECATED
#  endif
#endif

#endif /* MVVM_VIEW_EXPORT_H */

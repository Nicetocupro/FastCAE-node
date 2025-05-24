
#ifndef MVVM_MODEL_EXPORT_H
#define MVVM_MODEL_EXPORT_H

#ifdef MVVM_MODEL_STATIC_DEFINE
#  define MVVM_MODEL_EXPORT
#  define MVVM_MODEL_NO_EXPORT
#else
#  ifndef MVVM_MODEL_EXPORT
#    ifdef mvvm_model_EXPORTS
        /* We are building this library */
#      define MVVM_MODEL_EXPORT __declspec(dllexport)
#    else
        /* We are using this library */
#      define MVVM_MODEL_EXPORT __declspec(dllimport)
#    endif
#  endif

#  ifndef MVVM_MODEL_NO_EXPORT
#    define MVVM_MODEL_NO_EXPORT 
#  endif
#endif

#ifndef MVVM_MODEL_DEPRECATED
#  define MVVM_MODEL_DEPRECATED __declspec(deprecated)
#endif

#ifndef MVVM_MODEL_DEPRECATED_EXPORT
#  define MVVM_MODEL_DEPRECATED_EXPORT MVVM_MODEL_EXPORT MVVM_MODEL_DEPRECATED
#endif

#ifndef MVVM_MODEL_DEPRECATED_NO_EXPORT
#  define MVVM_MODEL_DEPRECATED_NO_EXPORT MVVM_MODEL_NO_EXPORT MVVM_MODEL_DEPRECATED
#endif

/* NOLINTNEXTLINE(readability-avoid-unconditional-preprocessor-if) */
#if 0 /* DEFINE_NO_DEPRECATED */
#  ifndef MVVM_MODEL_NO_DEPRECATED
#    define MVVM_MODEL_NO_DEPRECATED
#  endif
#endif

#endif /* MVVM_MODEL_EXPORT_H */

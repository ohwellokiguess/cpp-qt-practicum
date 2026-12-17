@echo off
SetLocal EnableDelayedExpansion
(set PATH=C:\programs\qt\6.12.1\msvc2022_64\bin;!PATH!)
if defined QT_PLUGIN_PATH (
    set QT_PLUGIN_PATH=C:\programs\qt\6.12.1\msvc2022_64\plugins;!QT_PLUGIN_PATH!
) else (
    set QT_PLUGIN_PATH=C:\programs\qt\6.12.1\msvc2022_64\plugins
)
%*
EndLocal

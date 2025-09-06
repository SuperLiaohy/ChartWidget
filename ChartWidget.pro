QT += widgets charts

TEMPLATE = lib
DEFINES += CHARTWIDGET_LIBRARY

CONFIG += c++17
message("Current Qt Version: $$QT_VERSION")

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    chartwidget.cpp

HEADERS += \
    ChartWidget_global.h \
    chartwidget.h

# Default rules for deployment.
unix {
    target.path = /usr/lib
}
!isEmpty(target.path): INSTALLS += target

# 2. 定义头文件的安装目标 (这是您缺少的部分)
headers.path = /usr/local/include/ChartWidget # 安装到带项目名的子目录，非常好的实践
headers.files = chartwidget.h ChartWidget_global.h
INSTALLS += headers

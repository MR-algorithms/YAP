#ifndef DATAMANAGER_H
#define DATAMANAGER_H

#include <QString>
#include <vector>
#include <complex>
#include "Interface/Interfaces.h"
#include "DataSample/datapackage.h"

namespace Yap{struct IData; }



struct RawDataInfo
{
    unsigned int freq_point_count;
    unsigned int phase_point_count;
    unsigned int slice_count;
    unsigned int dim4;
    unsigned int dim5;
    unsigned int dim6;
    unsigned int channel_count;

    RawDataInfo() : freq_point_count(0), phase_point_count(0), slice_count(0), dim4(0), dim5(0), dim6(0), channel_count(0) {}
    bool operator == (const RawDataInfo& rhs) const{
        return freq_point_count == rhs.freq_point_count &&
            phase_point_count == rhs.phase_point_count &&
            slice_count == rhs.slice_count &&
            dim4 == rhs.dim4 &&
            dim5 == rhs.dim5 &&
            dim6 == rhs.dim6 &&
            channel_count == rhs.channel_count;
    }
};

class DataManager
{
public:
    static DataManager& GetHandle();
    bool Load(const QString& image_path);
    bool Demo1D();
    bool Demo2D();
    bool RecieveData(DataPackage &package, int cmd_id);
/*

    bool ViewPrescan(const std::wstring& pipe);

    bool Save(const QString &raw_data_path, bool save_param = true);
    bool ExportJpeg(Yap::SmartPtr<Yap::IData> data, const QString &jpeg_path);

    bool SetImage(Yap::IData* data);
*/
private:
    DataManager();
    static DataManager s_instance;
    RawDataInfo _dataInfo;

    Yap::SmartPtr<IProcessor> _pipeline;

    bool LoadFidRecon(const QString& file_path);

    bool ProcessFidfile(const QString& file_path, const QString& pipe);

    Yap::SmartPtr<Yap::IData> CreateDemoIData2D();
    Yap::SmartPtr<Yap::IData> CreateDemoIData1D();
    Yap::SmartPtr<Yap::IData> CreateIData1D(SampleDataData &data);

    bool NewScan(SampleDataStart &start);
    bool InputToPipeline(SampleDataData &data);
    bool DrawData1D(SampleDataData &data);
    bool End(SampleDataEnd &end);

    /*
    bool LoadImage(const std::wstring& file_path);
    bool LoadNiuImage(const std::wstring& file_path);
//    bool LoadFid(const std::wstring& file_path);



    void ToModule(unsigned short * dest, std::complex<float> * data, size_t size);

    bool CheckFiles();
    bool CopyFile(const QString& in_file_path, const QString& out_file_path);


    std::vector<std::pair<Yap::SmartPtr<Yap::IData>, Yap::SmartPtr<Yap::IVariableContainer>>> _images;
    Yap::SmartPtr<Yap::IVariableContainer> _properties;
    */
};

#endif // DATAMANAGER_H

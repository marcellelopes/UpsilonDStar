import FWCore.ParameterSet.Config as cms

from FWCore.ParameterSet.VarParsing import VarParsing

options = VarParsing('analysis')

options.register(
    'filename',
    '',
    VarParsing.multiplicity.singleton,
    VarParsing.varType.string,
    'Input ROOT file'
)

options.parseArguments()

filename = options.filename

print("INPUT FILE =", filename)




process = cms.Process("testUpsilonDstar")

# initialize MessageLogger and output report
process.load("FWCore.MessageLogger.MessageLogger_cfi")

process.load("TrackingTools/TransientTrack/TransientTrackBuilder_cfi")
process.load("Configuration.Geometry.GeometryRecoDB_cff")
process.load("Configuration.StandardSequences.MagneticField_cff")
process.load('Configuration.StandardSequences.FrontierConditions_GlobalTag_cff')
from Configuration.AlCa.GlobalTag import GlobalTag
process.load('Configuration/StandardSequences/FrontierConditions_GlobalTag_cff')
process.GlobalTag.globaltag = '150X_mcRun3_2024_realistic_v2'
#process.GlobalTag.globaltag = '140X_mcRun3_2024_realistic_v26'

process.MessageLogger.cerr.FwkReport.reportEvery = 1
process.MessageLogger.cerr.threshold = 'INFO'
process.MessageLogger.cerr.INFO = cms.untracked.PSet(
    limit = cms.untracked.int32(0)
)

process.maxEvents = cms.untracked.PSet( input = cms.untracked.int32(-1) )

#process.options = cms.untracked.PSet( wantSummary = cms.untracked.bool(False))

process.options = cms.untracked.PSet( wantSummary = cms.untracked.bool(False))
#TryToContinue = cms.untracked.vstring('ProductNotFound'))

#def load_events(filename):
    #with open(filename) as f:
        #return [line.strip() for line in f if line.strip()]

process.source = cms.Source("PoolSource", 
fileNames = cms.untracked.vstring('file:/eos/user/m/mlopesdo/CRAB_PrivateMC_2024/miniAOD_Upsilon_9to100_Dstar_2024/260701_154806/0000/'+filename)
#fileNames = cms.untracked.vstring('file:/eos/user/m/mlopesdo/CRAB_PrivateMC_2024/miniAOD_Upsilon_9to100_Dstar_2024/260701_154806/0000/MiniAOD_2024_546.root')
#fileNames = cms.untracked.vstring('file:/eos/user/m/mlopesdo/CRAB_PrivateMC_2024/AOD_Upsilon_9to100_DStar_2024/260701_012444/0000/'+filename)
)
#process.demo = cms.EDAnalyzer("testDStarUpsilon_AOD")
process.demo = cms.EDAnalyzer("testDStarUpsilon_miniAOD")

process.TFileService = cms.Service("TFileService",
          fileName = cms.string('hist_' + filename)
#          fileName = cms.string('hist_test.root')
)

process.p = cms.Path(process.demo)

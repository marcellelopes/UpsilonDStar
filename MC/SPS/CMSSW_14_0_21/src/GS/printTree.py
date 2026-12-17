import FWCore.ParameterSet.Config as cms

process = cms.Process("PrintTree")

#process.load( "FWCore/MessageLogger/data/MessageLogger.cfi" )
#process.load( "SimGeneral.HepPDTESSource.data.pythiapdt_cfi" )

process.maxEvents = cms.untracked.PSet( 
  input = cms.untracked.int32(50) 
)

process.source = cms.Source( "PoolSource",
  fileNames = cms.untracked.vstring( "file:/eos/user/m/mlopesdo/CRAB_PrivateMC/GS_Upsilon_9to100_Dstar_2023/260611_211018/0000/GS_2023_291.root" )
)

process.load("SimGeneral.HepPDTESSource.pythiapdt_cfi")
process.printTree = cms.EDAnalyzer("ParticleListDrawer",
  maxEventsToPrint = cms.untracked.int32(50),
  printVertex = cms.untracked.bool(False),
  printOnlyHardInteraction = cms.untracked.bool(False), # Print only status=3 particles. This will not work for Pythia8, which does not have any such particles.
  src = cms.InputTag("genParticles")
)

process.printEventNumber = cms.OutputModule("AsciiOutputModule")

process.p = cms.Path( 
  process.printTree
)

process.o = cms.EndPath( 
  process.printEventNumber 
)

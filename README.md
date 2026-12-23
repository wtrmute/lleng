```ASCII
   __    __    __                              
  / /   / /   /__\ __   __ _                   
 / /   / /   /_\| '_ \ / _` |                  
/ /___/ /___//__| | | | (_| |                  
\____/\____/\__/|_| |_|\__, |                  
                       |___/                   
   __                                          
  / /  __ _ _ __   __ _ _   _  __ _  __ _  ___ 
 / /  / _` | '_ \ / _` | | | |/ _` |/ _` |/ _ \
/ /__| (_| | | | | (_| | |_| | (_| | (_| |  __/
\____/\__,_|_| |_|\__, |\__,_|\__,_|\__, |\___|
   __             |___/     _       |___/      
  / /  ___  __ _ _ __ _ __ (_)_ __   __ _      
 / /  / _ \/ _` | '__| '_ \| | '_ \ / _` |     
/ /__|  __/ (_| | |  | | | | | | | | (_| |     
\____/\___|\__,_|_|  |_| |_|_|_| |_|\__, |     
   __            _                  |___/      
  /__\ __   __ _(_)_ __   ___                  
 /_\| '_ \ / _` | | '_ \ / _ \                 
//__| | | | (_| | | | | |  __/                 
\__/|_| |_|\__, |_|_| |_|\___|                 
           |___/                               
```
# The Language Learning Engine

**The Language Learning Engine (LLeng)** is a library which seeks to provide a back-end implementation of a language-learning app. It provides a state machine to control application lifecycles, store linguistic data about the target language, vocabulary, and a sequence of lessons which can be composed of exposition steps interspersed with exercises, both specially-made and automatically generated using a “substitution drill”-like method: the author sets up a number of alternative sequences and their respective answers with “slots” where different words from the repertoire of words known by the student can be placed, subject to restrictions defined by the author.

This project is, however, mostly concerned with providing the language-learning back-end which can be used by client applications which provide the user interface and hooks to operating system services which the engine uses to carry out its duties. This architecture allows easy porting to all kinds of architectures: from desktop applications in Win32, OSX or Unix systems to embedded Android, iOS or even WASM implementation simply by having the client provide the requisite hooks.

While there is nothing preventing someone from authoring a course teaching a world-spanning language, this engine has been designed to cater principally to _low-resource_ languages: endangered, dead, or even constructed languages. And as such, for these languages the figure of the author as a specialist on the praxis of the language is essential, and LLEng is designed to leverage this expertise as best as possible.

As such, the design philosophy prizes these principles:
1. The author as a specialist providing structural and lexical information, as well as reference recordings about the target language;
2. The student having local and pseudonymous access to all the information needed to carry out the task of language learning, independent from access to a face-to-face tutor;
3. The use of an open standard, based on the in-process [SQLite](https://sqlite.org/) database with a public schema, which allows independent access to the data of the course and eventually even competing implementations to this project, if someone deems it convenient;
4. Independent ability to drill vocabulary using Spaced Repetition, which potentializes the ability of the student to memorize the vocabulary of the language;
5. Means for the user to communicate feedback about particular steps or exercises which the client application can eventually send back to the author for course improvement;

We feel that this project will allow many languages which languish under low resources to document and allow learning uncoupled from the need for a large contingent of available tutors.

## API

The API of the engine is the interface through which it communicates with the client application, which authors will use to author the course and students will use to learn. It has been designed to be minimalist and play well not only with regular clients compiled using C and C++, but also languages and platforms which can communicate with C libraries through a Foreign Function Interface (FFI). Therefore, it is composed of a small amount of data types and functions, and most of the communication is done through messages encoded using [JavaScript Object Notation (JSON)](https://www.rfc-editor.org/info/rfc8259/), a simple, well-understood, and easily implementable standard for data interchange.

It is composed of **two principal public types and seven functions,** described by the public API header `include/lleng.h` in the following sections:

### Data types

TBD

### Functions

TBD

## Engine requests

TBD

## Course structure

TBD

### Structure of a `.langpack` file

TBD

### Course schema

TBD

### User progress tracking

TBD

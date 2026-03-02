// https://github.com/react-native-community/cli/blob/main/docs/dependencies.md

module.exports = {
  dependency: {
    platforms: {
      /**
       * @type {import('@react-native-community/cli-types').IOSDependencyParams}
       */
      ios: {},
      /**
       * @type {import('@react-native-community/cli-types').AndroidDependencyParams}
       */
      android: {},
      /**
       * React Native Windows — platform files live in windows/
       * Consumer apps should add the ClCompile entries from windows/ to their vcxproj.
       */
      windows: {},
    },
  },
}
